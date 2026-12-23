// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
// The people learning on this device (LearnerStore): who there is, what opening
// Learn shows on each kind of device, and that all of it is there after a
// restart - from a file, and from QSettings as in the browser.
#include "learn/cards/learner_store.hpp"

#include <catch2/catch_test_macros.hpp>
#include <catch2/generators/catch_generators.hpp>

#include <cube/learner/learner.hpp>

#include <QByteArray>
#include <QCoreApplication>
#include <QDir>
#include <QFile>
#include <QSettings>
#include <QString>
#include <QTemporaryDir>
#include <QVariantMap>
#include <QtGlobal>

using cube::app::LearnerStore;
using cube::platform::platform_info::DeviceKind;
using cube::teach::Learner;
using cube::teach::LessonId;

namespace {

// QSettings in a directory of this process's own, with nothing of ours in it.
void own_settings() {
    static QTemporaryDir dir;
    static const bool once = [] {
        QCoreApplication::setOrganizationName(QStringLiteral("Cubeulator"));
        QCoreApplication::setApplicationName(QStringLiteral("Cubeulator-tests"));
        QSettings::setDefaultFormat(QSettings::IniFormat);
        QSettings::setPath(QSettings::IniFormat, QSettings::UserScope, dir.path());
        return true;
    }();
    static_cast<void>(once);
    QSettings().remove(QStringLiteral("learn"));
}

// A device of a kind, with nothing kept on it yet. Where its records go: a file
// as on a phone or a computer, or QSettings as in the browser.
struct Device {
    explicit Device(DeviceKind kind, bool browser = false) {
        own_settings();
        place = {.kind = kind,
                 .file = browser ? QString() : QDir(dir.path()).filePath("data/learners.txt")};
    }
    QTemporaryDir dir;
    LearnerStore::Place place{};
};

[[nodiscard]] int number(LessonId lesson) {
    return static_cast<int>(lesson);
}

void tick(LearnerStore& store, LessonId lesson) {
    Learner learner = store.currentLearner();
    learner.ticked |= 1U << static_cast<unsigned>(lesson);
    learner.last = lesson;
    store.update(learner);
}

void open_lesson(LearnerStore& store, LessonId lesson) {
    Learner learner = store.currentLearner();
    learner.last = lesson;
    store.update(learner);
}

}  // namespace

TEST_CASE("there is always someone learning, and nothing is kept until something happens",
          "[learn][learners]") {
    const Device device(DeviceKind::family);
    const LearnerStore store(device.place);

    REQUIRE(store.learners().size() == 1);
    CHECK(store.current() == store.learners().front().toMap());
    CHECK_FALSE(store.current().value("pictureChosen").toBool());
    CHECK(store.current().value("ticked").toInt() == 0);
    CHECK(store.current().value("upTo").toInt() == number(LessonId::Meet3));
    CHECK(store.canAdd());
    CHECK_FALSE(store.wantsPicture());
    CHECK_FALSE(QFile::exists(device.place.file));
}

TEST_CASE("a phone is one person's: Learn always opens on their path", "[learn][learners]") {
    const Device device(DeviceKind::one_person);
    LearnerStore store(device.place);
    CHECK(store.deviceKind() == "onePerson");
    CHECK(store.opensOn() == "path");
    CHECK_FALSE(store.showsCards());

    tick(store, LessonId::Daisy);
    CHECK(store.opensOn() == "path");
    CHECK_FALSE(store.showsCards());
    CHECK_FALSE(store.wantsPicture());

    const LearnerStore again(device.place);
    CHECK(again.opensOn() == "path");
    CHECK(again.currentLearner() == store.currentLearner());
}

TEST_CASE(
    "a family's device opens on the path the first time, and on the cards once there is a tick",
    "[learn][learners]") {
    const Device device(DeviceKind::family);
    LearnerStore store(device.place);
    CHECK(store.deviceKind() == "family");
    CHECK(store.showsCards());
    CHECK(store.opensOn() == "path");

    // Looking round is not yet something to come back to as a card.
    open_lesson(store, LessonId::WhiteCross);
    CHECK(store.opensOn() == "path");
    CHECK_FALSE(store.wantsPicture());

    tick(store, LessonId::WhiteCross);
    CHECK(store.opensOn() == "cards");
    // And now there is a picture to choose.
    CHECK(store.wantsPicture());

    REQUIRE(store.setPicture(2, "  Ada  "));
    CHECK_FALSE(store.wantsPicture());
    CHECK(store.current().value("picture").toInt() == 2);
    CHECK(store.current().value("name").toString() == "Ada");
    CHECK(store.current().value("pictureChosen").toBool());
    CHECK(store.opensOn() == "cards");

    const LearnerStore again(device.place);
    CHECK(again.opensOn() == "cards");
    CHECK_FALSE(again.wantsPicture());
    CHECK(again.currentLearner() == store.currentLearner());
}

TEST_CASE("a picture chosen before any tick is a card to come back to", "[learn][learners]") {
    const Device device(DeviceKind::family);
    LearnerStore store(device.place);
    REQUIRE(store.setPicture(0, ""));
    CHECK(store.opensOn() == "cards");
    CHECK(LearnerStore(device.place).opensOn() == "cards");
}

TEST_CASE("a web visitor goes straight into lesson one, and is asked when they come back",
          "[learn][learners]") {
    const bool browser = GENERATE(true, false);
    const Device device(DeviceKind::visitor, browser);
    {
        LearnerStore first(device.place);
        CHECK(first.deviceKind() == "visitor");
        CHECK(first.opensOn() == "lesson");
        CHECK_FALSE(first.showsCards());

        // The lesson opens: they have arrived, and Learn is the path from then on.
        open_lesson(first, LessonId::Meet3);
        CHECK(first.opensOn() == "path");
        tick(first, LessonId::Meet3);
        open_lesson(first, LessonId::Daisy);
        CHECK(first.opensOn() == "path");
        CHECK_FALSE(first.showsCards());
        CHECK_FALSE(first.wantsPicture());
    }
    // Back in the same browser: carry on, or start fresh.
    LearnerStore back(device.place);
    CHECK(back.opensOn() == "cards");
    CHECK_FALSE(back.showsCards());
    CHECK(back.current().value("upTo").toInt() == number(LessonId::Daisy));

    // Start from the beginning takes the card away, and leaves the app as the first time.
    REQUIRE(back.remove(back.current().value("id").toInt()));
    CHECK(back.currentLearner().ticked == 0);
    CHECK(back.opensOn() == "lesson");
    CHECK(LearnerStore(device.place).opensOn() == "lesson");
}

TEST_CASE("a visitor who did nothing is a first visitor again", "[learn][learners]") {
    const Device device(DeviceKind::visitor, true);
    {
        LearnerStore first(device.place);
        open_lesson(first, LessonId::Meet3);
    }
    CHECK(LearnerStore(device.place).opensOn() == "lesson");
}

TEST_CASE("adding a person on the web turns the cards on", "[learn][learners]") {
    const Device device(DeviceKind::visitor, true);
    LearnerStore store(device.place);
    tick(store, LessonId::Meet3);
    const int second = store.add(4, "Bo");
    REQUIRE(second != 0);
    CHECK(store.showsCards());
    CHECK(store.opensOn() == "cards");
    CHECK(store.learners().size() == 2);
    CHECK(store.current().value("id").toInt() == second);
    // The first visitor has not picked a picture, and is asked when it is their turn.
    CHECK_FALSE(store.wantsPicture());
    REQUIRE(store.select(store.learners().front().toMap().value("id").toInt()));
    CHECK(store.wantsPicture());

    // The cards stay on with one left, once that one has a card of their own.
    REQUIRE(store.setPicture(1, ""));
    REQUIRE(store.remove(second));
    CHECK(store.showsCards());
    CHECK(LearnerStore(device.place).showsCards());
}

TEST_CASE("each person's progress is their own, and survives a restart", "[learn][learners]") {
    const bool browser = GENERATE(false, true);
    CAPTURE(browser);
    const Device device(DeviceKind::family, browser);
    int first = 0;
    int second = 0;
    {
        LearnerStore store(device.place);
        first = store.current().value("id").toInt();
        tick(store, LessonId::Meet3);
        tick(store, LessonId::Daisy);
        REQUIRE(store.setPicture(5, "Mum"));
        second = store.add(7, "");
        REQUIRE(second != 0);
        CHECK(second != first);
        CHECK(store.currentLearner().ticked == 0);
        tick(store, LessonId::WhiteSide2);
        Learner aloud = store.currentLearner();
        aloud.read_aloud = true;
        store.update(aloud);
    }
    CHECK(QFile::exists(device.place.file) != browser);

    LearnerStore store(device.place);
    REQUIRE(store.learners().size() == 2);
    // The one who was learning last still is.
    CHECK(store.current().value("id").toInt() == second);
    CHECK(store.currentLearner().picture == 7);
    CHECK(store.currentLearner().read_aloud);
    CHECK(store.currentLearner().last == LessonId::WhiteSide2);
    CHECK(store.currentLearner().ticked == 1U << static_cast<unsigned>(LessonId::WhiteSide2));

    REQUIRE(store.select(first));
    CHECK(store.currentLearner().name == "Mum");
    CHECK(store.currentLearner().picture == 5);
    CHECK(store.currentLearner().ticked == 0b11U);
    CHECK_FALSE(store.currentLearner().read_aloud);
    CHECK(LearnerStore(device.place).current().value("id").toInt() == first);
}

TEST_CASE("the lesson a person is up to is the next one not ticked", "[learn][learners]") {
    const Device device(DeviceKind::family);
    LearnerStore store(device.place);
    const auto up_to = [&store]() { return store.current().value("upTo").toInt(); };
    const auto finished = [&store]() { return store.current().value("finished").toBool(); };

    open_lesson(store, LessonId::MiddleLayer);
    CHECK(up_to() == number(LessonId::MiddleLayer));
    tick(store, LessonId::MiddleLayer);
    CHECK(up_to() == number(LessonId::YellowCross));
    // Someone who started half way, and reached the end, has the start left.
    tick(store, LessonId::TwistCorners3);
    CHECK(up_to() == number(LessonId::Meet3));
    CHECK_FALSE(finished());

    // The other course is counted by itself.
    open_lesson(store, LessonId::Meet2);
    CHECK(up_to() == number(LessonId::Meet2));
    for (const LessonId lesson : cube::teach::lessons_of(cube::teach::CourseId::Cube2)) {
        tick(store, lesson);
    }
    CHECK(finished());
}

TEST_CASE("cards are added up to the limit, and no further", "[learn][learners]") {
    const Device device(DeviceKind::family);
    LearnerStore store(device.place);
    CHECK(store.add(-1, "") == 0);
    CHECK(store.add(12, "") == 0);
    CHECK(store.learners().size() == 1);
    while (store.learners().size() < static_cast<qsizetype>(cube::teach::kLearnerLimit)) {
        REQUIRE(store.add(3, "") != 0);
    }
    CHECK_FALSE(store.canAdd());
    CHECK(store.add(3, "") == 0);
    CHECK(LearnerStore(device.place).learners().size() ==
          static_cast<qsizetype>(cube::teach::kLearnerLimit));
}

TEST_CASE("a new card does not look like the one nobody chose a picture for", "[learn][learners]") {
    const Device device(DeviceKind::family);
    LearnerStore store(device.place);
    tick(store, LessonId::Meet3);
    // The default card has picture 0, and so has the one added.
    REQUIRE(store.add(0, "") != 0);
    CHECK(store.learners().front().toMap().value("picture").toInt() != 0);
    CHECK(store.currentLearner().picture == 0);
}

TEST_CASE("a name is trimmed and kept to twenty characters", "[learn][learners]") {
    const Device device(DeviceKind::family);
    LearnerStore store(device.place);
    REQUIRE(store.add(1, QStringLiteral("  A very long name that goes on and on ")) != 0);
    CHECK(store.current().value("name").toString() == "A very long name tha");
    REQUIRE(store.setPicture(1, QStringLiteral(" \t ")));
    CHECK(store.current().value("name").toString().isEmpty());
    CHECK_FALSE(store.setPicture(40, "x"));
}

TEST_CASE("a card is removed with its progress", "[learn][learners]") {
    const Device device(DeviceKind::family);
    LearnerStore store(device.place);
    const int first = store.current().value("id").toInt();
    tick(store, LessonId::Daisy);
    REQUIRE(store.setPicture(1, "A"));
    const int second = store.add(2, "B");

    CHECK_FALSE(store.remove(999));
    CHECK_FALSE(store.select(999));
    // Removing the current one makes another current.
    REQUIRE(store.remove(second));
    CHECK(store.current().value("id").toInt() == first);
    REQUIRE(store.learners().size() == 1);

    // Removing the last leaves a default card, as the first time.
    REQUIRE(store.remove(first));
    REQUIRE(store.learners().size() == 1);
    CHECK(store.currentLearner().ticked == 0);
    CHECK(store.opensOn() == "path");
    CHECK(LearnerStore(device.place).opensOn() == "path");
}

TEST_CASE("starting again clears the ticks and keeps the card", "[learn][learners]") {
    const Device device(DeviceKind::one_person);
    LearnerStore store(device.place);
    tick(store, LessonId::Meet3);
    tick(store, LessonId::Daisy);
    Learner aloud = store.currentLearner();
    aloud.read_aloud = true;
    store.update(aloud);

    store.startAgain();
    CHECK(store.currentLearner().ticked == 0);
    CHECK(store.currentLearner().last == LessonId::Meet3);
    CHECK(store.currentLearner().read_aloud);
    CHECK(LearnerStore(device.place).currentLearner().ticked == 0);
}

TEST_CASE("forgetting everyone leaves the app as it is the first time", "[learn][learners]") {
    const bool browser = GENERATE(false, true);
    const Device device(DeviceKind::family, browser);
    LearnerStore store(device.place);
    tick(store, LessonId::Daisy);
    store.add(3, "C");

    store.forgetEveryone();
    CHECK(store.learners().size() == 1);
    CHECK(store.opensOn() == "path");
    CHECK(LearnerStore(device.place).opensOn() == "path");
}

TEST_CASE("records that cannot be read are set aside, not written over", "[learn][learners]") {
    SECTION("in a file") {
        const Device device(DeviceKind::family);
        REQUIRE(QDir(device.dir.path()).mkpath("data"));
        {
            QFile file(device.place.file);
            REQUIRE(file.open(QIODevice::WriteOnly));
            file.write("cubeulator-learners 9\nsomething newer\n");
        }
        LearnerStore store(device.place);
        CHECK(store.learners().size() == 1);
        CHECK(store.opensOn() == "path");
        tick(store, LessonId::Daisy);

        QFile aside(device.place.file + ".unreadable");
        REQUIRE(aside.open(QIODevice::ReadOnly));
        CHECK(aside.readAll() == "cubeulator-learners 9\nsomething newer\n");
    }
    SECTION("in the browser's storage") {
        const Device device(DeviceKind::visitor, true);
        QSettings().setValue("learn/records", QStringLiteral("not records"));
        const LearnerStore store(device.place);
        CHECK(store.opensOn() == "lesson");
        CHECK(QSettings().value("learn/unreadableRecords").toString() == "not records");
    }
}

TEST_CASE("a request for the cards screen is taken once", "[learn][learners]") {
    const Device device(DeviceKind::family);
    LearnerStore store(device.place);
    CHECK(store.takeRequest().isEmpty());
    store.request("add");
    CHECK(store.takeRequest() == "add");
    CHECK(store.takeRequest().isEmpty());
}

TEST_CASE("someone who backs out of picking a picture is asked again next time",
          "[learn][learners]") {
    const Device device(DeviceKind::family);
    LearnerStore store(device.place);
    tick(store, LessonId::Meet3);
    REQUIRE(store.wantsPicture());
    store.request("picture");
    CHECK_FALSE(store.wantsPicture());
    CHECK_FALSE(store.current().value("pictureChosen").toBool());
    CHECK(LearnerStore(device.place).wantsPicture());
}

TEST_CASE("this computer keeps the records beside the history of solves", "[learn][learners]") {
    const QTemporaryDir dir;
    const QByteArray before = qgetenv("CUBEULATOR_DATA_DIR");
    qputenv("CUBEULATOR_DATA_DIR", dir.path().toLocal8Bit());
    const LearnerStore::Place place = LearnerStore::thisDevice();
    if (before.isEmpty()) {
        qunsetenv("CUBEULATOR_DATA_DIR");
    } else {
        qputenv("CUBEULATOR_DATA_DIR", before);
    }
    CHECK(place.kind == DeviceKind::family);
    CHECK(place.file == QDir(dir.path()).filePath("learners.txt"));
}
