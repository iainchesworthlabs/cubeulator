// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
// The screenshot tour: a picture of every screen - and of the states of the
// scan and solve screens - in the narrow and wide layouts, light and dark.
//
// This is the review surface the experience plan names: CI uploads the
// directory, and a designer, a translator or a store-listing author can look
// at what the app looks like without building it. Every picture is of drawn
// frames; nobody is in them.
//
// The test also asserts what a picture can tell a machine: that each one was
// written and is not one flat colour. Whether it is right is for a person.

#include "app.hpp"
#include "fake_camera.hpp"
#include "scan_script.hpp"

#include "app_runtime.hpp"
#include "learn/cards/learner_store.hpp"
#include "learn/path/learn_controller.hpp"

#include <catch2/catch_test_macros.hpp>

#include <cube/nxn/cube.hpp>
#include <cube/solver/solver.hpp>
#include <cube/teach/teach.hpp>

#include <QColor>
#include <QFileInfo>
#include <QImage>
#include <QMetaObject>
#include <QQuickItem>
#include <QQuickWindow>
#include <QVariant>

#include <cstddef>
#include <cstdint>
#include <set>
#include <string>
#include <vector>

namespace {

using cube::systest::App;
using cube::systest::FakeCamera;

struct Variant {
    const char* layout;
    QSize size;
    const char* theme;
};

const std::vector<Variant> kVariants = {
    {"narrow", cube::systest::kPhone, "light"}, {"narrow", cube::systest::kPhone, "dark"},
    {"wide", cube::systest::kDesktop, "light"}, {"wide", cube::systest::kDesktop, "dark"},
    {"ipad", cube::systest::kTablet, "light"},  {"ipad", cube::systest::kTablet, "dark"},
};

struct Tour {
    App& app;
    const Variant& variant;
    std::vector<QString> written;

    void shoot(const QString& name) {
        app.park_pointer();
        app.settle();
        written.push_back(app.shot(
            QString("%1-%2-%3")
                .arg(name, QString::fromUtf8(variant.layout), QString::fromUtf8(variant.theme))));
    }
};

// The camera as the pictures want it, for as long as this is in scope: a bare
// wall behind the cube, put back for the cases that come after.
struct BareWall {
    BareWall() { cube::test::bare_wall() = true; }
    ~BareWall() { cube::test::bare_wall() = false; }
    BareWall(const BareWall&) = delete;
    BareWall& operator=(const BareWall&) = delete;
};

// One layout's pictures, light and dark. The two layouts are cases (and ctest
// entries) of their own so that they can run side by side: the tour is the
// longest thing in the suite on a software renderer, and half of it is a
// third of the job's time when it is one entry.
void tour_layout(const std::string& layout) {
    // The pictures are the review surface: the cube as it is, light probe
    // and all.
    App& app = App::fresh(App::Start::launch, App::Scene3D::full);
    // Pictures that do not depend on when they were taken: the launch cube
    // holds still. (Its turning is checked in render_test.cpp.)
    app.settings_state().setProperty("cubeAutoRotate", false);
    const BareWall wall;

    const cube::solver::Cube cube = cube::systest::scramble(3);
    std::vector<QString> all;

    std::size_t variants = 0;
    for (const Variant& variant : kVariants) {
        if (layout != variant.layout) {
            continue;
        }
        ++variants;
        INFO("variant " << variant.layout << " " << variant.theme);
        app.go("launch");
        FakeCamera::instance().reset();
        // A rear camera, as a phone's: its preview is not mirrored, so the cube
        // in it matches the sides drawn from what was read.
        FakeCamera::instance().set_devices(
            {cube::platform::camera::DeviceInfo{.identifier = "fake:0",
                                                .display_name = "Test camera (drawn frames)",
                                                .facing = cube::platform::camera::Facing::rear}});
        app.runtime().camera().refreshDevices();
        REQUIRE(app.wait_for([&]() { return !app.runtime().camera().busy(); }));
        // The history starts empty in every variant: what the last one left (the 5x5's
        // solve) would be a third row in this one's picture.
        app.runtime().history().clear();
        app.resize(variant.size);
        app.set_theme(QString::fromUtf8(variant.theme));
        Tour tour{app, variant, {}};
        auto& scan = app.runtime().directScan();
        auto& solve = app.runtime().solve();

        // Launch, and the settings opened from it.
        tour.shoot("launch");
        app.click("launch.settings");
        REQUIRE(app.wait_for([&]() { return app.screen() == "settings"; }));
        tour.shoot("settings");

        // About, from the end of the settings, and the licences it leads to; then
        // back out the way they were entered.
        app.click("settings.about");
        REQUIRE(app.wait_for([&]() { return app.screen() == "about"; }));
        tour.shoot("about");
        app.click("about.licences");
        REQUIRE(app.wait_for([&]() { return app.screen() == "licences"; }));
        tour.shoot("licences");
        app.click("licences.back");
        REQUIRE(app.wait_for([&]() { return app.screen() == "about"; }));
        app.click("about.back");
        REQUIRE(app.wait_for([&]() { return app.screen() == "settings"; }));
        app.click("settings.back");
        REQUIRE(app.wait_for([&]() { return app.screen() == "launch"; }));

        // Help, over Home: the topics, and the one with a picture.
        app.click("launch.help");
        REQUIRE(app.wait_for([&]() { return app.screen() == "help"; }));
        tour.shoot("help");
        app.click("help.topic.holding");
        app.settle();
        tour.shoot("help-holding");
        app.click("help.back");
        app.click("help.back");
        REQUIRE(app.wait_for([&]() { return app.screen() == "launch"; }));

        // The screen no control on a desktop leads to.
        app.go("permission");
        tour.shoot("permission");
        app.go("launch");

        // A camera that will not start.
        FakeCamera::instance().fail_next_start(cube::CubeError::camera_not_found);
        app.click("launch.startScan");
        REQUIRE(app.wait_for([&]() { return !scan.cameraError().isEmpty(); }));
        tour.shoot("scan-camera-unavailable");
        app.click_button("Cancel");
        REQUIRE(app.wait_for([&]() { return app.screen() == "launch"; }));
        REQUIRE(app.wait_for([&]() { return !scan.starting(); }));

        // The scan, side by side.
        app.click("launch.startScan");
        REQUIRE(app.wait_for([&]() { return scan.running(); }));
        cube::systest::show_empty_room();
        REQUIRE(app.wait_for([&]() { return !scan.settingUp(); }));
        tour.shoot("scan-looking");

        // A cube held on a corner: a dot on each sticker of the sides in view, one
        // colour to a side. Then the room again and a fresh start, so that the walk
        // below begins with no side read, as it did.
        cube::systest::show_corner(cube);
        REQUIRE(app.wait_for([&]() { return scan.cornerPoints().size() == 3; }));
        tour.shoot("scan-corner");
        cube::systest::show_empty_room();
        REQUIRE(app.wait_for([&]() { return scan.cornerPoints().isEmpty(); }));
        if (scan.sidesRead() > 0) {
            app.click_button("Start again");
            REQUIRE(app.wait_for([&]() { return scan.sidesRead() == 0 && !scan.settingUp(); }));
        }

        // Held a little smaller and higher than the default pose, so that the whole side
        // shows above the size buttons and the chips.
        cube::systest::show_side(cube::test::outside_view(cube, cube::solver::kAllFaces[0]), 1,
                                 cube::test::Pose{.centre = {320.0F, 150.0F}, .pitch = 36.0F});
        REQUIRE(app.wait_for([&]() { return scan.reading() || scan.sidesRead() == 1; }, 30'000));
        tour.shoot("scan-reading");

        FakeCamera::instance().clear_script();
        cube::systest::show_empty_room();
        cube::systest::show_sides(cube, 3);
        REQUIRE(app.wait_for([&]() { return scan.sidesRead() == 3; }, 60'000));
        cube::systest::show_empty_room();
        tour.shoot("scan-three-sides");

        for (std::size_t i = 3; i < cube::solver::kAllFaces.size(); ++i) {
            cube::systest::show_side(cube::test::outside_view(cube, cube::solver::kAllFaces[i]));
            cube::systest::show_empty_room();
        }
        REQUIRE(app.wait_for([&]() { return scan.complete(); }, 60'000));
        // The headline and the chips' outlines turn green over a fifth of a second, and
        // the beat before the solution is over a second: the picture is taken in the beat,
        // once they have.
        CHECK(app.wait_for(
            [&]() {
                const QQuickItem* headline = app.find_text(QStringLiteral("Cube read"));
                return headline != nullptr &&
                       headline->property("color").value<QColor>() == QColor("#3FE05A");
            },
            1000));
        tour.written.push_back(app.shot(
            QString("scan-cube-read-%1-%2")
                .arg(QString::fromUtf8(variant.layout), QString::fromUtf8(variant.theme))));

        // The solution, at the start, part way and done. The pictures want
        // the cube in those places, not the press that gets it there (the
        // journey presses every move), so the controller is stepped directly:
        // a press plays the turn and waits for it, ninety times a variant, and
        // on a software renderer that was most of the tour.
        REQUIRE(app.wait_for([&]() { return app.screen() == "solve"; }, 180'000));
        const int total = solve.totalMoves();
        REQUIRE(total > 0);
        const auto step_to = [&](int index) {
            while (solve.moveIndex() < index) {
                solve.nextMove();
            }
            app.pump(20);
        };
        tour.shoot("solve-start");
        step_to(total / 2);
        tour.shoot("solve-middle");
        step_to(total);
        REQUIRE(solve.atEnd());
        tour.shoot("solve-end");

        // Finish leads to the complete screen.
        app.click("solve.next");
        REQUIRE(app.wait_for([&]() { return app.screen() == "complete"; }));
        tour.shoot("complete");

        // And Look at the solution again opens the solution: as it was scanned, part
        // way (put there, as the solve is above: the journey presses the
        // rows) and solved (the End key). Its position is its own, so the
        // solve's stays at its end.
        app.click("complete.review");
        REQUIRE(app.wait_for([&]() { return app.screen() == "solution"; }));
        tour.shoot("solution-start");
        REQUIRE(QMetaObject::invokeMethod(app.screen_item(), "jumpTo", Q_ARG(QVariant, total / 2)));
        app.pump(80);
        tour.shoot("solution-middle");
        app.key(Qt::Key_End);
        tour.shoot("solution-end");
        REQUIRE(solve.atEnd());
        app.click("solution.back");
        REQUIRE(app.wait_for([&]() { return app.screen() == "complete"; }));

        app.go("launch");
        REQUIRE(app.wait_for([&]() { return !scan.running() && !scan.starting(); }));

        // The history: the solve just finished, and another left part-way
        // (scanned, solved on its worker, three turns taken); then nothing.
        solve.solveCube(cube::systest::scramble(5));
        REQUIRE(app.wait_for([&]() { return !solve.isSolving(); }, 180'000));
        for (int i = 0; i < 3; ++i) {
            solve.nextMove();
        }
        app.click("launch.solveHistory");
        REQUIRE(app.wait_for([&]() { return app.screen() == "history"; }));
        app.pump(120);
        tour.shoot("history");
        // Carrying the unfinished one on: the question, and what to try.
        app.click("history.row1");
        REQUIRE(app.wait_for([&]() { return app.screen() == "hold"; }));
        REQUIRE(app.wait_for([&]() { return !solve.isSolving(); }, 180'000));
        tour.shoot("hold");
        app.click("hold.differs");
        tour.shoot("hold-differs");
        app.key(Qt::Key_Escape);
        app.key(Qt::Key_Escape);
        REQUIRE(app.wait_for([&]() { return app.screen() == "launch"; }));
        app.click("launch.solveHistory");
        REQUIRE(app.wait_for([&]() { return app.screen() == "history"; }));
        app.runtime().history().clear();
        app.pump(120);
        tour.shoot("history-empty");
        app.click("history.back");
        REQUIRE(app.wait_for([&]() { return app.screen() == "launch"; }));

        // A scan that cannot settle: six sides that fit together two ways. What the
        // scan says, the colours screen that Examine the colours leads to (with the
        // ways to turn a side that make a cube), and the same screen over a cube the
        // camera read with two stickers it was unsure of.
        const auto patterned = cube::test::patterned_cube();
        REQUIRE(patterned.has_value());
        app.click("launch.startScan");
        REQUIRE(app.wait_for([&]() { return scan.running(); }));
        cube::systest::show_cube(*patterned);
        REQUIRE(app.wait_for([&]() { return scan.conflicted(); }, 60'000));
        REQUIRE(app.wait_for([&]() { return app.find("scan.checkColours") != nullptr; }));
        app.pump(120);
        tour.shoot("scan-ambiguous");
        app.click("scan.checkColours");
        REQUIRE(app.wait_for([&]() { return app.screen() == "colours"; }));
        app.pump(80);
        REQUIRE(app.find("colours.fix.0") != nullptr);
        // The ways to turn a side are under the colours: scrolled to, as a finger would.
        int last_fix = 0;
        while (app.find(QString("colours.fix.%1").arg(last_fix + 1)) != nullptr) {
            ++last_fix;
        }
        app.reveal(QString("colours.fix.%1").arg(last_fix));
        tour.shoot("colours-turn");

        const cube::nxn::NCube read =
            cube::nxn::random_scramble({.size = 3, .seed = 6, .moves = 40});
        cube::app::Reading doubtful;
        doubtful.size = 3;
        for (const cube::solver::Color colour : read.facelets()) {
            doubtful.stickers.push_back(static_cast<std::int8_t>(colour));
        }
        doubtful.doubtful.assign(doubtful.stickers.size(), 0);
        const std::size_t front = static_cast<std::size_t>(cube::solver::Face::F) * 9;
        doubtful.doubtful.at(front) = 1;
        doubtful.doubtful.at(front + 7) = 1;
        app.runtime().controllers().colours.loadReading(doubtful);
        app.pump(80);
        app.click("colours.side.F");
        tour.shoot("colours-doubt");

        app.click("colours.back");
        app.pump(80);
        if (app.screen() == "colours") {
            app.click("colours.discard.confirm");
        }
        REQUIRE(app.wait_for([&]() { return app.screen() == "scan"; }));
        // Wait for the camera to be open before leaving: a Cancel pressed while it is still
        // opening can lose its stop to the end of the start (see the report), and this is
        // the walk's own order everywhere else (review_test.cpp does the same).
        REQUIRE(app.wait_for([&]() { return scan.running(); }));
        app.click_button("Cancel");
        REQUIRE(app.wait_for([&]() { return app.screen() == "launch"; }));
        REQUIRE(app.wait_for([&]() { return !scan.running() && !scan.starting(); }));

        // Different size of cube: the entry screen with a 5x5's scramble typed in,
        // the colours screen with the top and front of a 4x4 painted, and the
        // 5x5's solve and review at the first turn of a layer inside the cube.
        const auto type_scramble = [&](const QString& text) {
            QQuickItem* box = app.find("entry.scramble");
            REQUIRE(box != nullptr);
            REQUIRE(box->setProperty("text", text));
            app.pump(40);
        };
        const QString five = QStringLiteral("R U 2R' F2 3Rw Uw' L2 2D B' 2F Rw2 U 3L' D2 Fw");
        app.click("launch.other");
        REQUIRE(app.wait_for([&]() { return app.screen() == "entry"; }));
        app.click("entry.size.5");
        type_scramble(five);
        tour.shoot("entry");

        // A move that is not one: the screen says so, and selects it.
        type_scramble(QStringLiteral("R U 2R' F2 3Rw Q Uw' L2 2D B'"));
        app.click("entry.solve");
        REQUIRE(app.wait_for([&]() { return app.find("entry.error") != nullptr; }));
        tour.shoot("entry-error");
        type_scramble(five);
        REQUIRE(app.find("entry.error") == nullptr);

        app.click("entry.size.4");
        app.click("entry.colours");
        REQUIRE(app.wait_for([&]() { return app.screen() == "colours"; }));
        const cube::nxn::NCube four =
            cube::nxn::random_scramble({.size = 4, .seed = 5, .moves = 60});
        auto& entered = app.runtime().controllers().colours;
        for (const char* side : {"U", "F"}) {
            const auto face = side[0] == 'U' ? cube::solver::Face::U : cube::solver::Face::F;
            for (int row = 0; row < 4; ++row) {
                for (int col = 0; col < 4; ++col) {
                    entered.paint(QString::fromLatin1(side), (row * 4) + col,
                                  static_cast<int>(four.at(face, row, col)));
                }
            }
        }
        app.click("colours.side.F");
        // The count of what is still to paint, and Solve, are under the colours.
        app.reveal("colours.solve");
        tour.shoot("colours");
        app.click("colours.back");
        app.click("colours.discard.confirm");
        REQUIRE(app.wait_for([&]() { return app.screen() == "entry"; }));

        app.click("entry.size.5");
        type_scramble(five);
        app.click("entry.solve");
        REQUIRE(app.wait_for([&]() { return app.screen() == "solve"; }));
        REQUIRE(app.wait_for([&]() { return !solve.isSolving(); }, 180'000));
        REQUIRE(solve.size() == 5);
        // A few turns in, at the next turn of a layer inside the cube.
        for (int i = 0; i < 5 && !solve.atEnd(); ++i) {
            solve.nextMove();
        }
        while (!solve.atEnd() && solve.currentMoveFirst() == 0) {
            solve.nextMove();
        }
        const int inner = solve.moveIndex();
        app.pump(40);
        tour.shoot("solve-big-middle");
        while (!solve.atEnd()) {
            solve.nextMove();
        }
        app.click("solve.next");
        REQUIRE(app.wait_for([&]() { return app.screen() == "complete"; }));
        app.click("complete.review");
        REQUIRE(app.wait_for([&]() { return app.screen() == "solution"; }));
        REQUIRE(QMetaObject::invokeMethod(app.screen_item(), "jumpTo", Q_ARG(QVariant, inner)));
        app.pump(80);
        tour.shoot("solution-big-middle");
        app.click("solution.back");
        REQUIRE(app.wait_for([&]() { return app.screen() == "complete"; }));

        // Learn: the path of someone who has made a start, and the lesson that is next, with
        // its drawings. The learner is put back as the other cases expect to find it.
        {
            using cube::app::LearnController;
            auto& learn = app.runtime().controllers().learn;
            auto& store = app.runtime().controllers().learners;
            cube::teach::Learner learner = store.currentLearner();
            const cube::teach::Learner before = learner;
            learner.ticked = (1U << LearnController::Meet3) | (1U << LearnController::Daisy);
            learner.last = static_cast<cube::teach::LessonId>(LearnController::Daisy);
            store.update(learner);
            learn.endCelebration();
            learn.setCourse(LearnController::Cube3);
            app.go("learn");
            REQUIRE(app.wait_for([&]() { return app.screen() == "learn"; }));
            tour.shoot("learn-path");
            REQUIRE(app.wait_for([&]() { return app.find("learn.row3") != nullptr; }));
            app.pump(150);
            app.click("learn.row3");
            REQUIRE(app.wait_for([&]() { return app.screen() == "lesson"; }));
            tour.shoot("learn-lesson");
            learn.endCelebration();
            store.update(before);
        }
        app.go("launch");

        for (const QString& path : tour.written) {
            INFO("picture " << path.toStdString());
            REQUIRE(QFileInfo::exists(path));
            const QImage image(path);
            REQUIRE_FALSE(image.isNull());
            std::set<QRgb> colours;
            for (int y = 0; y < image.height(); y += 7) {
                for (int x = 0; x < image.width(); x += 7) {
                    colours.insert(image.pixel(x, y));
                }
            }
            // Not a blank window: a screen has text and shapes on it.
            CHECK(colours.size() > 6);
            all.push_back(path);
        }
    }

    // Thirty-four pictures a variant, two variants a layout.
    CHECK(variants == 2);
    CHECK(all.size() == 34 * variants);
}

}  // namespace

TEST_CASE("the screenshot tour: every screen in the narrow layout, light and dark",
          "[system][tour][narrow]") {
    tour_layout("narrow");
}

TEST_CASE("the screenshot tour: every screen in the wide layout, light and dark",
          "[system][tour][wide]") {
    tour_layout("wide");
}

// The App Store's iPad pictures. It has no ctest entry: it is run by hand when the
// pictures are made (tools/store/make_screenshots.py), and the iPad's layout is
// held by layout_test.cpp.
TEST_CASE("the screenshot tour: every screen on an iPad, light and dark", "[system][tour][ipad]") {
    tour_layout("ipad");
}
