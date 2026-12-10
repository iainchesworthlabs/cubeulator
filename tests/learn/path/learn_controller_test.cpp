// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
// What the Learn screens are about (LearnController).
#include "learn/path/learn_controller.hpp"
#include "learn/cards/learner_store.hpp"

#include "colour_name.hpp"

#include <cube/nxn/cube.hpp>
#include <cube/nxn/outside_view.hpp>
#include <cube/teach/teach.hpp>

#include <catch2/catch_test_macros.hpp>

#include <QDir>
#include <QString>
#include <QTemporaryDir>
#include <QVariantList>
#include <QVariantMap>

#include <cstddef>
#include <vector>

using cube::app::LearnController;
using cube::app::LearnerStore;
using cube::platform::platform_info::DeviceKind;

namespace {

// A device with nobody on it yet, its records in a folder of the test's own.
class Device {
public:
    explicit Device(DeviceKind kind = DeviceKind::family)
        : place_{.kind = kind, .file = QDir(dir_.path()).filePath("learners.txt")} {
        // Who was last learning is in the settings, which every case shares.
        LearnerStore(place_).forgetEveryone();
    }
    [[nodiscard]] const LearnerStore::Place& place() const { return place_; }

private:
    QTemporaryDir dir_;
    LearnerStore::Place place_;
};

// How many of the lessons listed are ticked.
[[nodiscard]] int ticked(const LearnController& learn) {
    int count = 0;
    for (const QVariant& lesson : learn.lessons()) {
        count += lesson.toMap().value(QStringLiteral("ticked")).toBool() ? 1 : 0;
    }
    return count;
}

[[nodiscard]] QString letter(cube::solver::Face face) {
    constexpr const char* kLetters = "UDLRFB";
    return QString(QChar::fromLatin1(kLetters[static_cast<int>(face)]));
}

}  // namespace

TEST_CASE("opening a lesson opens its course and is remembered", "[learn][path]") {
    const Device device;
    LearnerStore learners(device.place());
    LearnController learn(learners);
    CHECK(learn.course() == LearnController::Cube3);
    CHECK(learn.cubeSize() == 3);
    CHECK(learn.lessons().size() == 9);

    REQUIRE(learn.openLesson(LearnController::PlaceCorners2));
    CHECK(learn.lesson() == LearnController::PlaceCorners2);
    CHECK(learn.course() == LearnController::Cube2);
    CHECK(learn.cubeSize() == 2);
    CHECK(learn.lessons().size() == 4);
    CHECK(learn.learner().value(QStringLiteral("last")).toInt() == LearnController::PlaceCorners2);
}

TEST_CASE("a number that is no lesson opens and ticks nothing", "[learn][path]") {
    const Device device;
    LearnerStore learners(device.place());
    LearnController learn(learners);
    CHECK_FALSE(learn.openLesson(-1));
    CHECK_FALSE(learn.openLesson(13));
    learn.tick(13);
    learn.tick(-1);
    CHECK(learn.learner().value(QStringLiteral("ticked")).toInt() == 0);
    CHECK(learn.celebrating() == -1);
    CHECK(learn.goalStickers(13).isEmpty());
}

TEST_CASE("a tick is the learner's, and is listed", "[learn][path]") {
    const Device device;
    LearnerStore learners(device.place());
    LearnController learn(learners);
    CHECK(ticked(learn) == 0);
    learn.tick(LearnController::Daisy);
    learn.tick(LearnController::Daisy);
    CHECK(ticked(learn) == 1);
    CHECK(learn.lessons().at(1).toMap().value(QStringLiteral("ticked")).toBool());
    CHECK_FALSE(learn.lessonTicked());
    REQUIRE(learn.openLesson(LearnController::Daisy));
    CHECK(learn.lessonTicked());
}

TEST_CASE("a lesson ticked for the first time is celebrated, once", "[learn][path]") {
    const Device device;
    LearnerStore learners(device.place());
    LearnController learn(learners);
    REQUIRE(learn.openLesson(LearnController::Daisy));
    CHECK(learn.celebrating() == -1);

    learn.tick(LearnController::Daisy);
    CHECK(learn.celebrating() == LearnController::Daisy);
    learn.endCelebration();
    CHECK(learn.celebrating() == -1);
    // Done again is not news.
    learn.tick(LearnController::Daisy);
    CHECK(learn.celebrating() == -1);

    // Opening another lesson leaves a celebration behind.
    learn.tick(LearnController::WhiteCross);
    CHECK(learn.celebrating() == LearnController::WhiteCross);
    REQUIRE(learn.openLesson(LearnController::WhiteCorners));
    CHECK(learn.celebrating() == -1);
}

TEST_CASE("up next is the lesson last open, or else the first not done", "[learn][path]") {
    const Device device;
    LearnerStore learners(device.place());
    LearnController learn(learners);
    CHECK(learn.upNext() == LearnController::Meet3);

    // The one last open, though earlier ones are not done: none is locked.
    REQUIRE(learn.openLesson(LearnController::MiddleLayer));
    CHECK(learn.upNext() == LearnController::MiddleLayer);

    // Once that is done, the first that is not.
    learn.tick(LearnController::MiddleLayer);
    CHECK(learn.upNext() == LearnController::Meet3);
    learn.tick(LearnController::Meet3);
    CHECK(learn.upNext() == LearnController::Daisy);

    // The other course has its own.
    learn.setCourse(LearnController::Cube2);
    CHECK(learn.upNext() == LearnController::Meet2);
}

TEST_CASE("the next lesson goes on through the course, and back for what was missed",
          "[learn][path]") {
    const Device device;
    LearnerStore learners(device.place());
    LearnController learn(learners);
    REQUIRE(learn.openLesson(LearnController::Daisy));
    CHECK(learn.nextLesson() == LearnController::WhiteCross);

    // One already done is passed over.
    learn.tick(LearnController::WhiteCross);
    CHECK(learn.nextLesson() == LearnController::WhiteCorners);

    // At the end of the course, back to the first that is still to do.
    REQUIRE(learn.openLesson(LearnController::TwistCorners3));
    CHECK(learn.nextLesson() == LearnController::Meet3);
}

TEST_CASE("a course is done when every one of its lessons is", "[learn][path]") {
    const Device device;
    LearnerStore learners(device.place());
    LearnController learn(learners);
    REQUIRE(learn.openLesson(LearnController::Meet2));
    for (const int lesson :
         {LearnController::Meet2, LearnController::WhiteSide2, LearnController::PlaceCorners2}) {
        learn.tick(lesson);
    }
    CHECK_FALSE(learn.courseDone());
    CHECK(learn.nextLesson() == LearnController::TwistCorners2);
    learn.tick(LearnController::TwistCorners2);
    CHECK(learn.courseDone());
    CHECK_FALSE(learn.otherCourseDone());
    CHECK(learn.upNext() == -1);
    CHECK(learn.nextLesson() == -1);

    learn.setCourse(LearnController::Cube3);
    CHECK_FALSE(learn.courseDone());
    CHECK(learn.otherCourseDone());
}

TEST_CASE("what changes about the open lesson is told", "[learn][path]") {
    const Device device;
    LearnerStore learners(device.place());
    LearnController learn(learners);
    int progress = 0;
    int celebrations = 0;
    QObject::connect(&learn, &LearnController::progressChanged, [&progress]() { ++progress; });
    QObject::connect(&learn, &LearnController::celebratingChanged,
                     [&celebrations]() { ++celebrations; });
    REQUIRE(learn.openLesson(LearnController::Daisy));
    CHECK(progress > 0);
    progress = 0;
    learn.tick(LearnController::Daisy);
    CHECK(progress > 0);
    CHECK(celebrations == 1);
}

TEST_CASE("coming back, the path is of the course the learner was in", "[learn][path]") {
    // An iPhone, which goes straight to the path: nothing else says which course.
    const Device phone(DeviceKind::one_person);
    {
        LearnerStore learners(phone.place());
        LearnController learn(learners);
        REQUIRE(learn.openLesson(LearnController::PlaceCorners2));
    }
    // The next time the app is opened.
    LearnerStore learners(phone.place());
    const LearnController learn(learners);
    CHECK(learners.opensOn() == "path");
    CHECK(learn.course() == LearnController::Cube2);
    CHECK(learn.lesson() == LearnController::PlaceCorners2);
    CHECK(learn.upNext() == LearnController::PlaceCorners2);
}

TEST_CASE("the course is that of whoever is learning", "[learn][path]") {
    const Device device;
    LearnerStore learners(device.place());
    LearnController learn(learners);
    const int first = learners.current().value(QStringLiteral("id")).toInt();
    REQUIRE(learn.openLesson(LearnController::Daisy));

    // Someone new starts at the beginning, and does the 2x2.
    const int second = learners.add(3, QStringLiteral("Sam"));
    REQUIRE(second != 0);
    CHECK(learn.course() == LearnController::Cube3);
    CHECK(learn.lesson() == LearnController::Meet3);
    REQUIRE(learn.openLesson(LearnController::WhiteSide2));

    REQUIRE(learners.select(first));
    CHECK(learn.course() == LearnController::Cube3);
    CHECK(learn.lesson() == LearnController::Daisy);
    REQUIRE(learners.select(second));
    CHECK(learn.course() == LearnController::Cube2);
    CHECK(learn.lesson() == LearnController::WhiteSide2);
}

TEST_CASE("starting again goes back to the first lesson of the 3x3", "[learn][path]") {
    const Device device;
    LearnerStore learners(device.place());
    LearnController learn(learners);
    REQUIRE(learn.openLesson(LearnController::WhiteSide2));
    learn.tick(LearnController::WhiteSide2);
    learners.startAgain();
    CHECK(learn.course() == LearnController::Cube3);
    CHECK(learn.lesson() == LearnController::Meet3);
    CHECK(learn.celebrating() == -1);
    CHECK(ticked(learn) == 0);
}

TEST_CASE("the last card taken away leaves no trace of its course", "[learn][path]") {
    const Device device;
    LearnerStore learners(device.place());
    LearnController learn(learners);
    REQUIRE(learn.openLesson(LearnController::WhiteSide2));
    // The card made in its place can have the same number.
    REQUIRE(learners.remove(learners.current().value(QStringLiteral("id")).toInt()));
    CHECK(learn.course() == LearnController::Cube3);
    CHECK(learn.lesson() == LearnController::Meet3);
}

TEST_CASE("a tick leaves the course on show alone", "[learn][path]") {
    const Device device;
    LearnerStore learners(device.place());
    LearnController learn(learners);
    REQUIRE(learn.openLesson(LearnController::Daisy));
    // Looking at the other course's path, with the switch.
    learn.setCourse(LearnController::Cube2);
    learn.tick(LearnController::Daisy);
    CHECK(learn.course() == LearnController::Cube2);
}

TEST_CASE("a goal is painted as each side is seen from outside, the rest left blank",
          "[learn][path]") {
    // A scrambled cube, so that a side painted as its own mirror image shows;
    // what matters is its white stickers, so that greying the wrong ones does.
    for (const int size : {2, 3}) {
        cube::teach::Goal goal{cube::nxn::random_scramble({.size = size, .seed = 7, .moves = 30})};
        for (std::size_t facelet = 0; facelet < goal.cube.facelets().size(); ++facelet) {
            if (goal.cube.facelet(facelet) == cube::solver::Color::White) {
                goal.facelets.push_back(facelet);
            }
        }
        const QVariantMap painted = LearnController::painted(goal);
        REQUIRE(painted.size() == 6);
        for (const cube::solver::Face face : cube::solver::kAllFaces) {
            INFO("side " << letter(face).toStdString() << " of a " << size << "x" << size);
            const QVariantList colours = painted.value(letter(face)).toList();
            const std::vector<cube::solver::Color> seen = cube::nxn::outside_view(goal.cube, face);
            REQUIRE(colours.size() == static_cast<qsizetype>(seen.size()));
            for (std::size_t i = 0; i < seen.size(); ++i) {
                const QString expected =
                    seen[i] == cube::solver::Color::White ? colour_name(seen[i]) : QString();
                CHECK(colours.at(static_cast<qsizetype>(i)).toString() == expected);
            }
        }
    }
}

TEST_CASE("every lesson's goal is a cube of its course's size", "[learn][path]") {
    const Device device;
    LearnerStore learners(device.place());
    const LearnController learn(learners);
    for (int lesson = 0; lesson < static_cast<int>(cube::teach::kLessonCount); ++lesson) {
        INFO("lesson " << lesson);
        const auto id = static_cast<cube::teach::LessonId>(lesson);
        const int size = cube::teach::cube_size(cube::teach::course_of(id));
        const QVariantMap sides = learn.goalStickers(lesson);
        REQUIRE(sides.size() == 6);
        for (const QVariant& side : sides) {
            CHECK(side.toList().size() == static_cast<qsizetype>(size) * size);
        }
    }
}
