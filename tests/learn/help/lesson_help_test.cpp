// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
// Help in layers (LessonHelp): what it shows of a cube one press at a time, the
// turns it gives and follows, on the learner's own cube and on the cube on
// screen. Above all, that a learner who only ever presses Show me and Next can
// finish both courses.
#include "learn/help/lesson_help.hpp"

#include "colour_name.hpp"
#include "controllers/direct_scan.hpp"
#include "controllers/held_cube.hpp"
#include "learn/cards/learner_store.hpp"
#include "learn/common/lesson_camera.hpp"
#include "learn/common/lesson_parts.hpp"
#include "learn/path/learn_controller.hpp"
#include "solve_controller.hpp"
#include "unit/drawn_cube.hpp"
#include "unit/two_by_two_done_two_ways.hpp"

#include <cube/nxn/cube.hpp>
#include <cube/nxn/geometry.hpp>
#include <cube/solver/cube.hpp>
#include <cube/solver/hold.hpp>
#include <cube/solver/solver.hpp>
#include <cube/teach/teach.hpp>
#include <cube/vision/direct_scan.hpp>

#include <catch2/catch_test_macros.hpp>

#include <QCoreApplication>
#include <QDir>
#include <QElapsedTimer>
#include <QEventLoop>
#include <QString>
#include <QStringList>
#include <QTemporaryDir>
#include <QVariantList>
#include <QVariantMap>

#include <chrono>
#include <cstddef>
#include <optional>
#include <set>
#include <vector>

using cube::app::DirectScan;
using cube::app::HeldCube;
using cube::app::LearnController;
using cube::app::LearnerStore;
using cube::app::LessonCamera;
using cube::app::LessonHelp;
using cube::app::LessonParts;
using cube::nxn::NCube;
using cube::solver::Color;
using cube::solver::Face;
using cube::solver::Hold;
using cube::solver::Move;
using cube::teach::CourseId;
using cube::teach::LessonId;
using cube::teach::Report;

namespace {

// Help and what it is made with, wired as the app wires them as far as help
// needs: a scan a lesson asked for goes to the lessons' camera.
class Fixture {
public:
    Fixture() {
        learners_.forgetEveryone();
        QObject::connect(&scan, &DirectScan::scanCompleted, &camera, [this]() {
            if (camera.use() != LessonCamera::Off) {
                camera.takeScan();
            }
        });
    }

    // A panel coming up on a lesson, and going.
    void open(LessonId lesson) {
        visit_ = help.panelUp();
        help.open(static_cast<int>(lesson));
    }
    void close() { help.panelGone(visit_); }
    // The learner's cube, as if the camera had just read it.
    void read(const NCube& cube) {
        help.scan();
        help.useCube(cube);
    }
    // As many presses as it takes to get to the turns.
    void press_to_show_me() {
        while (help.stage() == LessonHelp::WhichPiece || help.stage() == LessonHelp::Idea) {
            help.deeper();
        }
    }

private:
    QTemporaryDir dir_;
    LearnerStore learners_{
        LearnerStore::Place{.kind = cube::platform::platform_info::DeviceKind::family,
                            .file = QDir(dir_.path()).filePath("learners.txt")}};
    int visit_ = 0;

public:
    LearnController learn{learners_};
    DirectScan scan;
    LessonCamera camera{scan};
    SolveController solve;
    HeldCube held{scan, solve};
    LessonHelp help{LessonParts{learn, camera, scan, solve, held}};
};

[[nodiscard]] NCube scrambled(CourseId course, unsigned seed) {
    return course == CourseId::Cube3
               ? NCube::from_cube3(cube::solver::random_scramble(seed))
               : cube::nxn::random_scramble({.size = 2, .seed = seed, .moves = 20});
}

[[nodiscard]] Color colour_called(const QString& name) {
    std::optional<Color> found;
    for (const Color colour :
         {Color::White, Color::Yellow, Color::Green, Color::Blue, Color::Orange, Color::Red}) {
        if (name == colour_name(colour)) {
            found = colour;
        }
    }
    INFO("the colour called " << name.toStdString());
    REQUIRE(found.has_value());
    return *found;
}

[[nodiscard]] QString letter(Face face) {
    return QString(QChar::fromLatin1("UDLRFB"[static_cast<int>(face)]));
}

[[nodiscard]] Face face_called(QChar name) {
    std::optional<Face> found;
    for (const Face face : cube::solver::kAllFaces) {
        if (letter(face) == name) {
            found = face;
        }
    }
    INFO("the side called " << name.toLatin1());
    REQUIRE(found.has_value());
    return *found;
}

// The cube QML is given to draw, read back as a cube: held as the learner holds
// it, U on top and F in front.
[[nodiscard]] NCube drawn(const QVariantMap& picture) {
    const int size = picture.value(QStringLiteral("size")).toInt();
    const QVariantMap colours = picture.value(QStringLiteral("colours")).toMap();
    const cube::nxn::Geometry& geometry = cube::nxn::Geometry::of(size);
    std::vector<Color> facelets(geometry.facelet_count());
    for (const Face face : cube::solver::kAllFaces) {
        const QVariantList names = colours.value(letter(face)).toList();
        REQUIRE(names.size() == static_cast<qsizetype>(size) * size);
        for (int row = 0; row < size; ++row) {
            for (int col = 0; col < size; ++col) {
                const bool mirrored = face == Face::R || face == Face::B;
                const std::size_t at = geometry.index(face, face == Face::D ? size - 1 - row : row,
                                                      mirrored ? size - 1 - col : col);
                facelets.at(at) = colour_called(names.at((row * size) + col).toString());
            }
        }
    }
    return NCube::from_facelets(size, facelets).value();
}

// How many stickers of the picture are lit at `level`.
[[nodiscard]] int lit(const QVariantMap& picture, int level) {
    int count = 0;
    const QVariantMap light = picture.value(QStringLiteral("light")).toMap();
    for (const QVariant& side : light) {
        for (const QVariant& sticker : side.toList()) {
            count += sticker.toInt() == level ? 1 : 0;
        }
    }
    return count;
}

// "R1" made on a cube held U up and F in front.
void make(NCube& cube, const QString& turn) {
    REQUIRE(turn.size() == 2);
    cube.apply(Move{.face = face_called(turn.at(0)), .turns = turn.at(1).digitValue()});
}

[[nodiscard]] bool lesson_made(const NCube& cube, LessonId lesson) {
    const auto report = cube::teach::check(cube, lesson);
    return report && report->verdict == Report::Verdict::Done;
}

[[nodiscard]] bool meeting(LessonId lesson) {
    return lesson == LessonId::Meet3 || lesson == LessonId::Meet2;
}

// A cube whose next step towards the white corners is a few turns long.
[[nodiscard]] NCube with_a_few_turns_to_make() {
    std::optional<NCube> found;
    for (unsigned seed = 0; !found && seed < 100; ++seed) {
        const NCube cube = cube::teach::make_drill(LessonId::WhiteCorners, seed)->start;
        if (cube::teach::next_step(cube, LessonId::WhiteCorners)->turns.size() >= 4) {
            found = cube;
        }
    }
    REQUIRE(found.has_value());
    return *found;
}

}  // namespace

TEST_CASE("help asks for the cube when the app does not know it", "[learn][help]") {
    Fixture f;
    f.open(LessonId::Daisy);
    CHECK(f.help.stage() == LessonHelp::NeedCube);
    CHECK_FALSE(f.help.shownCube().has_value());
    CHECK(f.help.cube().isEmpty());

    f.help.scan();
    CHECK(f.help.stage() == LessonHelp::Scanning);
    // Not allowed the camera: back to asking, and saying why.
    f.help.refuseCamera();
    CHECK(f.help.stage() == LessonHelp::NeedCube);
    CHECK(f.help.cameraRefused());

    // The cube on screen, set up so that the lesson is not yet made.
    f.help.useScreenCube();
    CHECK(f.help.stage() == LessonHelp::WhichPiece);
    CHECK(f.help.onScreen());
    CHECK_FALSE(f.help.canFollow());
    REQUIRE(f.help.shownCube().has_value());
    CHECK_FALSE(lesson_made(*f.help.shownCube(), LessonId::Daisy));

    f.close();
    CHECK(f.help.stage() == LessonHelp::Closed);
}

TEST_CASE("a panel that has been replaced puts nothing away", "[learn][help]") {
    Fixture f;
    const int first = f.help.panelUp();
    f.help.open(static_cast<int>(LessonId::Daisy));
    const int second = f.help.panelUp();
    f.help.panelGone(first);
    CHECK(f.help.stage() == LessonHelp::NeedCube);
    f.help.panelGone(second);
    CHECK(f.help.stage() == LessonHelp::Closed);
    // And a number that is no lesson opens nothing.
    f.help.open(99);
    CHECK(f.help.stage() == LessonHelp::Closed);
}

TEST_CASE("help goes one layer further with each press", "[learn][help]") {
    Fixture f;
    f.help.setDrillSeed(3);
    f.open(LessonId::WhiteCorners);
    f.help.useScreenCube();

    // Which piece: the corner, and the two centres it belongs between, in their
    // colours; the other four centres to find the way by; the rest greyed.
    REQUIRE(f.help.stage() == LessonHelp::WhichPiece);
    CHECK(f.help.stepLesson() == static_cast<int>(LessonId::WhiteCorners));
    CHECK(f.help.kind() == LessonHelp::Usual);
    CHECK(f.help.topColour() == QStringLiteral("Yellow"));
    CHECK_FALSE(f.help.frontColour().isEmpty());
    CHECK(lit(f.help.cube(), 2) == 5);
    CHECK(lit(f.help.cube(), 1) == 4);
    CHECK(lit(f.help.cube(), 0) == 54 - 9);

    f.help.deeper();
    REQUIRE(f.help.stage() == LessonHelp::Idea);
    CHECK(lit(f.help.cube(), 2) == 5);

    f.help.deeper();
    REQUIRE(f.help.stage() == LessonHelp::ShowMe);
    // The turns are shown in all their colours.
    CHECK(lit(f.help.cube(), 2) == 54);
    REQUIRE_FALSE(f.help.turns().isEmpty());
    CHECK(f.help.turn() == f.help.turns().first());
    CHECK(f.help.turnIndex() == 0);
    CHECK_FALSE(f.help.canGoBack());
    // There is nowhere deeper.
    f.help.deeper();
    CHECK(f.help.stage() == LessonHelp::ShowMe);
}

TEST_CASE("the cube is drawn as the learner holds it, and the turns are said of it that way",
          "[learn][help]") {
    // A 3x3's centres say which side is in front.
    Fixture f;
    for (unsigned seed = 1; seed <= 20; ++seed) {
        f.help.setDrillSeed(seed);
        f.open(LessonId::MiddleLayer);
        f.help.useScreenCube();
        const NCube held = drawn(f.help.cube());
        CHECK(held.at(Face::U, 1, 1) == colour_called(f.help.topColour()));
        CHECK(held.at(Face::F, 1, 1) == colour_called(f.help.frontColour()));
        f.close();
    }
    // A 2x2 is held with the white side it has underneath.
    for (unsigned seed = 1; seed <= 20; ++seed) {
        f.help.setDrillSeed(seed);
        f.open(LessonId::WhiteSide2);
        f.help.useScreenCube();
        CHECK(f.help.topColour().isEmpty());
        const NCube held = drawn(f.help.cube());
        int white_underneath = 0;
        for (int row = 0; row < 2; ++row) {
            for (int col = 0; col < 2; ++col) {
                white_underneath += held.at(Face::D, row, col) == Color::White ? 1 : 0;
            }
        }
        CHECK(white_underneath >= 3);
        f.close();
    }
}

TEST_CASE("a learner can finish both courses on Show me alone, with one scan", "[learn][help]") {
    std::set<LessonHelp::Kind> kinds;
    Fixture f;
    for (unsigned seed = 1; seed <= 40; ++seed) {
        for (const CourseId course : {CourseId::Cube3, CourseId::Cube2}) {
            INFO("the " << cube::teach::cube_size(course) << "x course, scramble " << seed);
            f.camera.forget();
            const NCube mixed = scrambled(course, seed);
            bool scanned = false;
            for (const LessonId lesson : cube::teach::lessons_of(course)) {
                if (meeting(lesson)) {
                    continue;
                }
                INFO("lesson " << static_cast<int>(lesson));
                f.open(lesson);
                if (!scanned) {
                    f.read(mixed);
                    scanned = true;
                }
                // The cube carries on from the lesson before: nothing to scan,
                // and nothing missing from it.
                REQUIRE((f.help.stage() == LessonHelp::WhichPiece ||
                         f.help.stage() == LessonHelp::Done));
                f.press_to_show_me();
                int presses = 0;
                while (f.help.stage() == LessonHelp::ShowMe) {
                    REQUIRE(++presses < 600);
                    kinds.insert(f.help.kind());
                    const QString turn = f.help.turn();
                    const int index = f.help.turnIndex();
                    NCube then = drawn(f.help.cube());
                    make(then, turn);
                    // What the camera follows is the same cube, held the same.
                    REQUIRE(f.solve.plan().current_cube() == *f.help.shownCube());
                    REQUIRE(f.held.up() == f.help.holdUp());
                    REQUIRE(f.held.front() == f.help.holdFront());

                    f.help.advance();
                    // Within a step the cube drawn is the one before, with the
                    // turn said made on it.
                    if (f.help.stage() == LessonHelp::ShowMe && f.help.turnIndex() == index + 1) {
                        REQUIRE(drawn(f.help.cube()) == then);
                    }
                }
                REQUIRE(f.help.stage() == LessonHelp::Done);
                REQUIRE(lesson_made(*f.help.shownCube(), lesson));
                CHECK(f.help.turns().isEmpty());
                f.close();
            }
            // The last lesson leaves the cube solved.
            f.open(cube::teach::lessons_of(course).back());
            REQUIRE(f.help.stage() == LessonHelp::Done);
            CHECK(f.help.shownCube()->is_solved());
            f.close();
        }
    }
    // Every sort of step there are words for came up.
    CHECK(kinds.size() == 8);
}

TEST_CASE("every lesson can be done by making its turns on the cube on screen", "[learn][help]") {
    Fixture f;
    for (const CourseId course : {CourseId::Cube3, CourseId::Cube2}) {
        for (const LessonId lesson : cube::teach::lessons_of(course)) {
            if (meeting(lesson)) {
                continue;
            }
            for (unsigned seed = 0; seed < 6; ++seed) {
                INFO("lesson " << static_cast<int>(lesson) << ", drill " << seed);
                f.help.setDrillSeed(seed);
                f.open(lesson);
                f.help.useScreenCube();
                f.press_to_show_me();
                int presses = 0;
                while (f.help.stage() == LessonHelp::ShowMe) {
                    REQUIRE(++presses < 300);
                    const QString turn = f.help.turn();
                    REQUIRE(turn.size() == 2);
                    const QString side = turn.left(1);
                    if (turn.at(1) == u'2') {
                        // A swipe is a quarter turn: two of them.
                        f.help.turnMade(side, 1);
                        REQUIRE(f.help.halfDone());
                        f.help.turnMade(side, 1);
                    } else {
                        f.help.turnMade(side, turn.at(1).digitValue());
                    }
                    REQUIRE_FALSE(f.help.offTrack());
                }
                REQUIRE(f.help.stage() == LessonHelp::Done);
                REQUIRE(lesson_made(*f.help.shownCube(), lesson));
                f.close();
            }
        }
    }
}

TEST_CASE("another drill is another cube", "[learn][help]") {
    Fixture f;
    f.help.setDrillSeed(1);
    f.open(LessonId::WhiteCorners);
    f.help.useScreenCube();
    const auto first = f.help.shownCube();
    f.help.useScreenCube();
    CHECK(f.help.stage() == LessonHelp::WhichPiece);
    CHECK(f.help.shownCube() != first);
}

TEST_CASE("a turn that was not asked for is said, and the way back given", "[learn][help]") {
    Fixture f;
    f.help.setDrillSeed(2);
    f.open(LessonId::WhiteCorners);
    f.help.useScreenCube();
    f.press_to_show_me();
    const QString asked = f.help.turn();
    REQUIRE(asked.at(1) != u'2');
    const NCube before = drawn(f.help.cube());

    // Another side: the turn to make now undoes it.
    const QString side = asked.startsWith(u'U') ? QStringLiteral("R") : QStringLiteral("U");
    f.help.turnMade(side, 1);
    CHECK(f.help.offTrack());
    CHECK(f.help.turn() == side + "3");
    CHECK(f.help.turnIndex() == 0);
    CHECK(f.help.canGoBack());
    // And another on top of that: they come off last first, by Next as well.
    f.help.turnMade(QStringLiteral("L"), 1);
    CHECK(f.help.turn() == QStringLiteral("L3"));
    f.help.advance();
    CHECK(f.help.turn() == side + "3");
    f.help.turnMade(side, 3);
    CHECK_FALSE(f.help.offTrack());
    CHECK(f.help.turn() == asked);
    CHECK(drawn(f.help.cube()) == before);

    // The side asked for, the wrong way: back, and then as it was asked.
    const int turns = asked.at(1).digitValue();
    f.help.turnMade(asked.left(1), 4 - turns);
    CHECK(f.help.offTrack());
    CHECK(f.help.turn() == asked);
    CHECK(f.help.turnIndex() == 0);
    f.help.turnMade(asked.left(1), turns);
    CHECK_FALSE(f.help.offTrack());
    CHECK(f.help.turnIndex() == 0);

    // Back one takes a stray off at once.
    f.help.turnMade(side, 1);
    f.help.back();
    CHECK_FALSE(f.help.offTrack());
    CHECK(drawn(f.help.cube()) == before);

    // A turn that is none changes nothing.
    f.help.turnMade(QStringLiteral("X"), 1);
    f.help.turnMade(side, 4);
    CHECK_FALSE(f.help.offTrack());
}

TEST_CASE("half a half turn is half way, whichever way round", "[learn][help]") {
    Fixture f;
    f.help.setDrillSeed(1);
    f.open(LessonId::WhiteCross);
    f.help.useScreenCube();
    f.press_to_show_me();
    // The cross drops a petal by turning its side twice.
    while (f.help.turn().at(1) != u'2') {
        f.help.advance();
        REQUIRE(f.help.stage() == LessonHelp::ShowMe);
    }
    const QString side = f.help.turn().left(1);
    const int index = f.help.turnIndex();

    f.help.turnMade(side, 3);
    CHECK(f.help.halfDone());
    CHECK_FALSE(f.help.offTrack());
    CHECK(f.help.turn() == side + "3");
    // Turned back, nothing has been made.
    f.help.turnMade(side, 1);
    CHECK_FALSE(f.help.halfDone());
    CHECK(f.help.turn() == side + "2");
    // Back one from half way takes the half off.
    f.help.turnMade(side, 1);
    f.help.back();
    CHECK_FALSE(f.help.halfDone());
    CHECK(f.help.turnIndex() == index);
    // Twice, and it is made.
    f.help.turnMade(side, 1);
    f.help.turnMade(side, 1);
    CHECK((f.help.turnIndex() == index + 1 || f.help.stage() == LessonHelp::Done));
}

TEST_CASE("Back one goes back a turn, on the learner's cube too", "[learn][help]") {
    Fixture f;
    f.open(LessonId::WhiteCorners);
    f.read(with_a_few_turns_to_make());
    f.press_to_show_me();
    REQUIRE(f.help.turns().size() >= 3);
    const auto after_one = [&]() {
        f.help.advance();
        return *f.help.shownCube();
    }();
    f.help.advance();
    CHECK(f.help.turnIndex() == 2);
    CHECK(f.help.canGoBack());

    f.help.back();
    CHECK(f.help.turnIndex() == 1);
    CHECK(*f.help.shownCube() == after_one);
    CHECK(f.solve.moveIndex() == 1);
    f.help.back();
    CHECK(f.help.turnIndex() == 0);
    CHECK_FALSE(f.help.canGoBack());
    f.help.back();
    CHECK(f.help.turnIndex() == 0);
}

TEST_CASE("help closed part way through a step carries on with it", "[learn][help]") {
    Fixture f;
    f.open(LessonId::WhiteCorners);
    f.read(with_a_few_turns_to_make());
    f.press_to_show_me();
    REQUIRE(f.help.turns().size() >= 3);
    f.help.advance();
    f.help.advance();
    const auto cube = f.help.shownCube();
    const QStringList turns = f.help.turns();
    f.close();

    // Part way through a pattern the cube looks broken; the step is kept.
    f.open(LessonId::WhiteCorners);
    CHECK(f.help.stage() == LessonHelp::ShowMe);
    CHECK(f.help.turnIndex() == 2);
    CHECK(f.help.turns() == turns);
    CHECK(f.help.shownCube() == cube);
    CHECK(f.solve.moveIndex() == 2);
    f.close();

    // Another lesson takes the cube as it stands.
    f.open(LessonId::MiddleLayer);
    CHECK(f.help.stage() != LessonHelp::NeedCube);
    CHECK(f.help.shownCube() == cube);
}

TEST_CASE("something that came loose is put back first, and said so", "[learn][help]") {
    Fixture f;
    // One white corner out, asked about a later lesson.
    f.open(LessonId::MiddleLayer);
    f.read(cube::teach::make_drill(LessonId::WhiteCorners, 0)->start);
    CHECK(f.help.stage() == LessonHelp::WhichPiece);
    CHECK(f.help.lesson() == static_cast<int>(LessonId::MiddleLayer));
    CHECK(f.help.stepLesson() == static_cast<int>(LessonId::WhiteCorners));
}

TEST_CASE("a cube that is not ready for the lesson is said to be, with a way on", "[learn][help]") {
    Fixture f;
    f.open(LessonId::MiddleLayer);
    f.read(scrambled(CourseId::Cube3, 7));
    REQUIRE(f.help.stage() == LessonHelp::NotReady);
    CHECK(f.help.stepLesson() < static_cast<int>(LessonId::MiddleLayer));
    // Take me there is help from where the cube is.
    f.help.helpFromHere();
    CHECK(f.help.stage() == LessonHelp::WhichPiece);
    f.close();

    // Asked for from outside (the ways of coming back), it goes straight in.
    f.help.takeMeThere();
    f.open(LessonId::MiddleLayer);
    CHECK(f.help.stage() == LessonHelp::WhichPiece);
    f.close();
    // Once only.
    f.open(LessonId::MiddleLayer);
    REQUIRE(f.help.stage() == LessonHelp::NotReady);
    f.help.takeMeThere();
    CHECK(f.help.stage() == LessonHelp::WhichPiece);
}

TEST_CASE("a cube that has what the lesson makes is said to be done", "[learn][help]") {
    Fixture f;
    f.open(LessonId::WhiteCross);
    f.read(NCube::solved(3).value());
    CHECK(f.help.stage() == LessonHelp::Done);
    CHECK(f.help.turns().isEmpty());
    CHECK(f.help.turn().isEmpty());
    CHECK(lit(f.help.cube(), 2) == 54);
    // Nothing to press Next on.
    f.help.advance();
    CHECK(f.help.stage() == LessonHelp::Done);
}

TEST_CASE("a cube that no one could hold is not guessed at", "[learn][help]") {
    Fixture f;
    f.open(LessonId::WhiteCross);
    // The wrong size for the lesson.
    f.read(NCube::solved(2).value());
    CHECK(f.help.stage() == LessonHelp::Unreadable);
    CHECK(f.help.cube().isEmpty());
}

TEST_CASE("the whole cube turned during the Twist is said, and put right", "[learn][help]") {
    // The Twist with one side in front, then, the cube turned round instead of
    // its top, with another. Turning the cube round changes nothing on it.
    const auto twist = [](NCube& cube, Face right) {
        for (int time = 0; time < 2; ++time) {
            cube.apply(Move{.face = right, .turns = 3});
            cube.apply(Move{.face = Face::D, .turns = 3});
            cube.apply(Move{.face = right, .turns = 1});
            cube.apply(Move{.face = Face::D, .turns = 1});
        }
    };
    for (const LessonId lesson : {LessonId::TwistCorners3, LessonId::TwistCorners2}) {
        INFO("lesson " << static_cast<int>(lesson));
        NCube cube = NCube::solved(cube::teach::cube_size(cube::teach::course_of(lesson))).value();
        twist(cube, Face::R);
        twist(cube, Face::B);
        REQUIRE(cube::teach::next_step(cube, lesson)->turned_whole_cube);

        Fixture f;
        f.open(lesson);
        f.read(cube);
        REQUIRE(f.help.stage() == LessonHelp::WhichPiece);
        CHECK(f.help.kind() == LessonHelp::WholeCube);
        CHECK(f.help.pattern() == QStringLiteral("twist"));
        // The Twist a whole number of times.
        CHECK(f.help.turns().size() % 4 == 0);

        // Following it puts the slip right, in three steps at most, and the
        // lesson then carries on to a solved cube.
        f.press_to_show_me();
        int back_steps = 0;
        int counted = -1;
        for (int presses = 0; f.help.stage() == LessonHelp::ShowMe; ++presses) {
            REQUIRE(presses < 300);
            if (f.help.kind() == LessonHelp::WholeCube && f.help.stepsDone() != counted) {
                counted = f.help.stepsDone();
                ++back_steps;
            }
            f.help.advance();
        }
        CHECK(back_steps >= 1);
        CHECK(back_steps <= 3);
        REQUIRE(f.help.stage() == LessonHelp::Done);
        CHECK(f.help.shownCube()->is_solved());
    }
}

TEST_CASE("the cube Check my cube worked out is helped with, without another scan",
          "[learn][help]") {
    Fixture f;
    const NCube checked = cube::teach::make_drill(LessonId::WhiteCorners, 1)->start;
    f.camera.keepCube(checked);

    f.open(LessonId::WhiteCorners);
    REQUIRE(f.help.stage() == LessonHelp::WhichPiece);
    CHECK_FALSE(f.help.onScreen());
    CHECK(*f.help.shownCube() == checked);
    // Check closed the camera: the turns are counted by Next.
    CHECK_FALSE(f.help.canFollow());
    f.press_to_show_me();
    f.help.advance();
    CHECK((f.help.turnIndex() == 1 || f.help.stepsDone() == 1));
    f.close();

    // And a check that could not tell which cube it was leaves none behind.
    f.camera.keepCube(std::nullopt);
    f.open(LessonId::WhiteCorners);
    CHECK(f.help.stage() == LessonHelp::NeedCube);
}

namespace {

// A scan of a 2x2 asked for by help, each side held long enough to count.
void show_two_by_two_to_help(Fixture& f, const NCube& cube, const cube::test::Drawing& drawing) {
    f.scan.setSize(2);
    f.scan.restart();
    f.help.scan();
    f.camera.setUse(LessonCamera::Scan);
    constexpr int kFrames = static_cast<int>(cube::vision::SideScan::kMinReads) + 4;
    for (const Face face : cube::solver::kAllFaces) {
        const cv::Mat side =
            cube::test::draw_side(cube::test::camera_view(cube, face), cube::test::Pose{}, drawing);
        for (int i = 0; i < kFrames; ++i) {
            f.scan.processFrame(side);
        }
        f.scan.processFrame(cube::test::room({640, 360}));
    }
}

// Runs the event loop until help has stopped looking, or ten seconds.
void wait_until_help_has_looked(const Fixture& f) {
    QElapsedTimer waited;
    waited.start();
    while (f.help.stage() == LessonHelp::Scanning && waited.elapsed() < 10'000) {
        QCoreApplication::processEvents(QEventLoop::AllEvents, 20);
    }
}

}  // namespace

TEST_CASE("a 2x2 whose sides fit several ways does not leave help waiting", "[learn][help]") {
    // Two cubes fit, and both have the white side made.
    const NCube either = cube::test::two_by_two_done_two_ways();
    Fixture f;
    f.open(LessonId::WhiteSide2);
    show_two_by_two_to_help(f, either, {});
    REQUIRE_FALSE(f.scan.complete());
    REQUIRE(f.scan.ambiguous());

    wait_until_help_has_looked(f);
    CHECK(f.help.stage() == LessonHelp::Done);
    REQUIRE(f.help.shownCube().has_value());
}

TEST_CASE("a 2x2 whose colours look alike is not guessed at: help asks for it again",
          "[learn][help]") {
    const NCube solved = NCube::solved(2).value();
    Fixture f;
    f.help.setPatience(std::chrono::milliseconds(600));
    f.open(LessonId::TwistCorners2);
    // Its orange as dark as its red: it could be a cube with the two the other way round.
    show_two_by_two_to_help(f, solved, cube::test::dark_orange_drawing());
    REQUIRE(f.scan.ambiguous());
    CHECK(f.help.stage() == LessonHelp::Scanning);

    wait_until_help_has_looked(f);
    CHECK(f.help.stage() == LessonHelp::ColoursAlike);
    CHECK_FALSE(f.help.shownCube().has_value());

    // Shown again in a better light, it is read.
    show_two_by_two_to_help(f, solved, {});
    wait_until_help_has_looked(f);
    CHECK(f.help.stage() == LessonHelp::Done);
}

TEST_CASE("help reads the cube through the camera and follows the turns it sees", "[learn][help]") {
    Fixture f;
    const cube::solver::Cube mixed = cube::solver::random_scramble(5);
    f.scan.setSize(3);
    f.scan.restart();
    f.open(LessonId::Daisy);
    f.help.scan();
    // What AppState.useLessonCamera("scan") does, without a camera to open.
    f.camera.setUse(LessonCamera::Scan);
    constexpr int kFrames = static_cast<int>(cube::vision::SideScan::kMinReads) + 4;
    for (const Face face : cube::solver::kAllFaces) {
        const cv::Mat side =
            cube::test::draw_side(cube::test::outside_view(mixed, face), cube::test::Pose{});
        for (int i = 0; i < kFrames; ++i) {
            f.scan.processFrame(side);
        }
        f.scan.processFrame(cube::test::room({640, 360}));
    }
    REQUIRE(f.camera.hasCube());
    REQUIRE(f.help.stage() == LessonHelp::WhichPiece);
    CHECK(*f.help.shownCube() == NCube::from_cube3(mixed));
    CHECK_FALSE(f.help.onScreen());
    // The camera that read it is still on, so its turns can be followed.
    CHECK(f.help.canFollow());

    // The camera sees the first turn made, from a hold it shows in.
    f.press_to_show_me();
    f.camera.setUse(LessonCamera::Watch);
    f.scan.setWatching(true);
    int seen = 0;
    QObject::connect(&f.held, &HeldCube::moveSeen, &f.help, [&]() {
        ++seen;
        f.help.advance();
    });
    const cube::solver::Cube now = f.solve.currentCube();
    const Move move = *f.solve.currentMove();
    const cube::solver::Cube moved = now.apply(move);
    std::optional<Hold> from;
    for (const Hold& hold : cube::solver::all_holds()) {
        if (cube::solver::side_at(hold, cube::solver::Place::Back) != move.face &&
            cube::solver::camera_view(moved, hold) != cube::solver::camera_view(now, hold)) {
            from = hold;
            break;
        }
    }
    REQUIRE(from.has_value());
    const auto show = [&](const cube::solver::Cube& cube) {
        const cv::Mat side =
            cube::test::draw_side(cube::solver::camera_view(cube, *from), cube::test::Pose{});
        for (int i = 0; i < HeldCube::kFramesToTrust + 2; ++i) {
            f.scan.processFrame(side);
        }
        f.scan.processFrame(cube::test::room({640, 360}));
    };
    show(now);
    CHECK(seen == 0);
    show(moved);
    CHECK(seen == 1);
    CHECK((f.help.turnIndex() == 1 || f.help.stepsDone() == 1));
    // (No camera was ever open here, which to help is the same as one that has
    // been closed: the colours it learnt are not trusted in the next.)
    CHECK_FALSE(f.help.canFollow());

    // A scan of another cube since: help is about that one.
    f.close();
    f.camera.forget();
    f.open(LessonId::Daisy);
    CHECK(f.help.stage() == LessonHelp::NeedCube);
}
