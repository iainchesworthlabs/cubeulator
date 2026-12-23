// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
// The on-screen cube in the real app: swiped, keyed and read to a screen reader.
//
// It is put over a screen that draws nothing of its own, in a box the size a
// lesson or a drill would give it, and used through the window: mouse, finger,
// keys and the accessibility tree. Which turn each swipe makes is held cube by
// cube in turnable_cube_test.cpp; what only a drawn window can show is that the
// cube is drawn where it takes the presses.

#include "app.hpp"
#include "diagnostics.hpp"

#include "app_runtime.hpp"

#include <catch2/catch_test_macros.hpp>

#include <cube/nxn/cube.hpp>
#include <cube/solver/cube.hpp>

#include <QAccessible>
#include <QColor>
#include <QImage>
#include <QJSValue>
#include <QMetaObject>
#include <QPointF>
#include <QPointingDevice>
#include <QQmlComponent>
#include <QQmlEngine>
#include <QQuickItem>
#include <QQuickWindow>
#include <QRectF>
#include <QString>
#include <QStringList>
#include <QUrl>
#include <QVariant>
#include <QVariantList>
#include <QtTest/QTest>

#include <array>
#include <cmath>
#include <limits>
#include <memory>
#include <vector>

using cube::nxn::NCube;
using cube::solver::Color;
using cube::solver::Face;
using cube::solver::Move;
using cube::systest::App;

namespace {

constexpr auto kHost = R"QML(
import QtQuick
import Cubeulator
Rectangle {
    id: host
    color: Theme.paper
    property int cubeSize: 3
    property rect box
    property var seen: []
    TurnableCube {
        objectName: "learn.cube"
        x: host.box.x; y: host.box.y
        width: host.box.width; height: host.box.height
        size: host.cubeSize
        onTurned: (face, turns) => host.seen = host.seen.concat([face + turns])
    }
}
)QML";

// The box a lesson gives the cube on a phone, and one on a computer.
const QRectF kLessonBoxNarrow(70, 68, 249, 249);
const QRectF kLessonBoxWide(576, 202, 300, 300);
// A phone's whole width, as a lesson with more room for it would give.
const QRectF kFullWidth(0, 68, 390, 440);
// A phone's whole screen under the bar: room for the buttons under the cube.
const QRectF kWholeScreen(0, 68, 390, 760);

// The cube on screen, for as long as this is.
class Host {
public:
    Host(App& app, const QRectF& box, int size = 3) : app_(app) {
        QQmlComponent component(&app.runtime().engine());
        component.setData(kHost, QUrl(QStringLiteral("qrc:/cube_system_test_host.qml")));
        INFO(component.errorString().toStdString());
        item_.reset(qobject_cast<QQuickItem*>(
            component.createWithInitialProperties({{"cubeSize", size}, {"box", box}})));
        REQUIRE(item_ != nullptr);
        QQuickItem* screen = app.screen_item();
        REQUIRE(screen != nullptr);
        item_->setParentItem(screen);
        item_->setSize(screen->size());
        item_->setZ(5);
        app.settle();
    }
    ~Host() {
        item_.reset();
        app_.pump(40);
    }
    Host(const Host&) = delete;
    Host& operator=(const Host&) = delete;

    [[nodiscard]] QQuickItem* item() const { return item_.get(); }
    [[nodiscard]] QQuickItem* cube() const { return named("learn.cube"); }
    [[nodiscard]] QObject* view() const {
        return qvariant_cast<QObject*>(cube()->property("cube"));
    }
    [[nodiscard]] QQuickItem* named(const char* name) const {
        QQuickItem* found = app_.find(QString::fromLatin1(name));
        INFO(name);
        REQUIRE(found != nullptr);
        return found;
    }
    [[nodiscard]] bool shown(const char* name) const {
        return app_.find(QString::fromLatin1(name)) != nullptr;
    }
    [[nodiscard]] QStringList seen() const { return item_->property("seen").toStringList(); }
    void forget() { item_->setProperty("seen", QVariantList()); }
    [[nodiscard]] QString words() const {
        return named("learn.cube.words")->property("text").toString();
    }

    // Where a point of the cube is in the window. The cube runs from -1 to 1:
    // x to its right side, y to its top, z to its front.
    [[nodiscard]] QPoint at(double x, double y, double z) const {
        QVariant result;
        REQUIRE(QMetaObject::invokeMethod(cube(), "cubePoint", Q_RETURN_ARG(QVariant, result),
                                          Q_ARG(QVariant, x), Q_ARG(QVariant, y),
                                          Q_ARG(QVariant, z)));
        return cube()->mapToScene(result.toPointF()).toPoint();
    }

    // The learner has made `count` turns and the cube has stopped moving.
    [[nodiscard]] bool turned(qsizetype count) const {
        return app_.wait_for(
            [&]() { return seen().size() >= count && !cube()->property("turning").toBool(); });
    }

private:
    App& app_;
    std::unique_ptr<QQuickItem> item_;
};

void mouse_swipe(App& app, const QPoint& from, const QPoint& to) {
    QTest::mousePress(&app.window(), Qt::LeftButton, Qt::NoModifier, from);
    for (int step = 1; step <= 6; ++step) {
        QTest::mouseMove(&app.window(), from + (to - from) * step / 6);
        app.pump(16);
    }
    QTest::mouseRelease(&app.window(), Qt::LeftButton, Qt::NoModifier, to);
    app.pump(40);
}

void finger_swipe(App& app, const QPoint& from, const QPoint& to) {
    static QPointingDevice* touch = QTest::createTouchDevice();
    QTest::touchEvent(&app.window(), touch).press(0, from, &app.window());
    app.pump(16);
    for (int step = 1; step <= 6; ++step) {
        QTest::touchEvent(&app.window(), touch)
            .move(0, from + (to - from) * step / 6, &app.window());
        app.pump(16);
    }
    QTest::touchEvent(&app.window(), touch).release(0, to, &app.window());
    app.pump(40);
}

// Which of the six sticker colours a pixel is: by its hue, since the lights
// make a side a little darker or paler than the palette has it.
[[nodiscard]] Color colour_of(const QColor& pixel) {
    if (pixel.hsvSaturationF() < 0.3F) {
        return Color::White;
    }
    const std::array<std::pair<Color, int>, 5> hues = {{{Color::Yellow, 44},
                                                        {Color::Orange, 26},
                                                        {Color::Red, 5},
                                                        {Color::Green, 141},
                                                        {Color::Blue, 210}}};
    Color best = Color::Yellow;
    int nearest = std::numeric_limits<int>::max();
    for (const auto& [colour, hue] : hues) {
        const int apart = std::abs(((pixel.hsvHue() - hue + 540) % 360) - 180);
        if (apart < nearest) {
            nearest = apart;
            best = colour;
        }
    }
    return best;
}

// Every sticker of the three sides in view, looked at in a grab of the window
// where the cube says it is, is the colour `cube` has there.
void expect_drawn(App& app, const Host& host, const NCube& cube) {
    app.pump(120);
    const QImage window = app.grab();
    const double ratio = window.devicePixelRatio();
    const int size = cube.size();
    // The middle of sticker number i of `size` across a side, from -1 to 1.
    const auto middle = [size](int i) { return ((2.0 * i) + 1.0) / size - 1.0; };
    for (int row = 0; row < size; ++row) {
        for (int col = 0; col < size; ++col) {
            // As NCube numbers them: U's rows go from the back, F's and R's
            // from the top; U's and F's columns from the left, R's from the back.
            const std::array<std::pair<Face, QPoint>, 3> stickers = {
                {{Face::U, host.at(middle(col), 1, middle(row))},
                 {Face::F, host.at(middle(col), -middle(row), 1)},
                 {Face::R, host.at(1, -middle(row), middle(col))}}};
            for (const auto& [face, at] : stickers) {
                const QColor pixel =
                    window.pixelColor(QPointF(at.x() * ratio, at.y() * ratio).toPoint());
                INFO("side " << static_cast<int>(face) << " row " << row << " col " << col << " at "
                             << at.x() << "," << at.y() << " is " << pixel.name().toStdString());
                CHECK(colour_of(pixel) == cube.at(face, row, col));
            }
        }
    }
}

[[nodiscard]] QAccessibleInterface* reader_sees(QQuickItem* item) {
    QAccessibleInterface* found = QAccessible::queryAccessibleInterface(item);
    REQUIRE(found != nullptr);
    return found;
}

void reader_presses(App& app, QQuickItem* item) {
    QAccessibleActionInterface* actions = reader_sees(item)->actionInterface();
    REQUIRE(actions != nullptr);
    actions->doAction(QAccessibleActionInterface::pressAction());
    app.pump(60);
}

struct Button {
    const char* name;
    const char* move;
    const char* label;
};
const std::array<Button, 12> kButtons = {{
    {"learn.cube.turn.U1", "U1", "Turn the top layer to the left"},
    {"learn.cube.turn.U3", "U3", "Turn the top layer to the right"},
    {"learn.cube.turn.L3", "L3", "Turn the left side up"},
    {"learn.cube.turn.R1", "R1", "Turn the right side up"},
    {"learn.cube.turn.L1", "L1", "Turn the left side down"},
    {"learn.cube.turn.R3", "R3", "Turn the right side down"},
    {"learn.cube.turn.D3", "D3", "Turn the bottom layer to the left"},
    {"learn.cube.turn.D1", "D1", "Turn the bottom layer to the right"},
    {"learn.cube.turn.F3", "F3", "Turn the front the opposite way to a clock"},
    {"learn.cube.turn.F1", "F1", "Turn the front the way a clock goes"},
    {"learn.cube.turn.B1", "B1", "Turn the back the opposite way to a clock"},
    {"learn.cube.turn.B3", "B3", "Turn the back the way a clock goes"},
}};

// The app's QML said nothing: a binding that threw, on the way in or on the way
// out, is a broken cube that every other check can miss.
void expect_quiet() {
    for (const cube::systest::QmlWarning& warning : cube::systest::take_qml_warnings()) {
        FAIL_CHECK(warning.where.toStdString() << ": " << warning.message.toStdString());
    }
}

[[nodiscard]] QRectF in_window(QQuickItem* item) {
    return item->mapRectToScene(item->boundingRect());
}

}  // namespace

TEST_CASE("the on-screen cube is drawn where it is swiped, and a mouse or a finger turns it",
          "[system][learn][cube]") {
    App& app = App::fresh(App::Start::elsewhere);
    static_cast<void>(cube::systest::take_qml_warnings());
    app.resize(cube::systest::kPhone);
    for (const int size : {3, 2}) {
        INFO(size << "x" << size);
        Host host(app, kFullWidth, size);
        NCube expected = NCube::solved(size).value();
        expect_drawn(app, host, expected);

        // How far from the middle the outer layers are.
        const double out = size == 3 ? 2.0 / 3.0 : 0.5;
        // The lesson's two turns: the top to the left with a mouse...
        mouse_swipe(app, host.at(0.45, out, 1), host.at(-0.55, out, 1));
        REQUIRE(host.turned(1));
        CHECK(host.seen() == QStringList{QStringLiteral("U1")});
        CHECK(host.words() == QStringLiteral("That was: Turn the top layer to the left"));
        expected.apply(Move{Face::U, 1});
        expect_drawn(app, host, expected);

        // ...and the right side up with a finger.
        finger_swipe(app, host.at(out, -0.45, 1), host.at(out, 0.55, 1));
        REQUIRE(host.turned(2));
        CHECK(host.seen() == (QStringList{QStringLiteral("U1"), QStringLiteral("R1")}));
        CHECK(host.words() == QStringLiteral("That was: Turn the right side up"));
        expected.apply(Move{Face::R, 1});
        expect_drawn(app, host, expected);

        // Beside the cube, a finger looks round it, and it comes back.
        const QPoint corner = host.named("learn.cube.area")->mapToScene(QPointF(6, 6)).toPoint();
        finger_swipe(app, corner, corner + QPoint(160, 60));
        REQUIRE(app.wait_for([&]() { return host.view()->property("dragYaw").toDouble() == 0.0; }));
        CHECK(host.seen().size() == 2);
        expect_drawn(app, host, expected);
    }
    expect_quiet();
}

TEST_CASE("the on-screen cube has a button for every turn, wherever there is room for them",
          "[system][learn][cube]") {
    App& app = App::fresh(App::Start::elsewhere);
    static_cast<void>(cube::systest::take_qml_warnings());
    struct Place {
        const char* what;
        QSize window;
        QRectF box;
        bool sheet;
    };
    const std::array<Place, 3> places = {{
        {"a lesson on a phone", cube::systest::kPhone, kLessonBoxNarrow, true},
        {"a lesson on a computer", cube::systest::kDesktop, kLessonBoxWide, true},
        {"the whole of a phone's screen", cube::systest::kPhone, kWholeScreen, false},
    }};
    for (const Place& place : places) {
        INFO(place.what);
        app.resize(place.window);
        // macOS keeps a window inside its screen, and a build server's is too
        // short for a phone. The sheet still comes up there and its buttons
        // are pressed; only whether it keeps clear of the cube goes unchecked.
        // Buttons under the cube would be off the bottom of the window.
        const bool fits = app.window().size() == place.window;
        if (!fits) {
            WARN(place.what << " does not fit on this screen");
            if (!place.sheet) {
                continue;
            }
        }
        Host host(app, place.box);
        CHECK_FALSE(host.shown("learn.cube.turn.U1"));
        app.click("learn.cube.buttons");
        app.settle();
        REQUIRE(host.shown("learn.cube.turn.U1"));
        CHECK(host.shown("learn.cube.sheet") == place.sheet);

        const QRectF window(QPointF(0, 0), QSizeF(app.window().size()));
        const QRectF whole = in_window(host.cube());
        if (place.sheet) {
            // All of it on the screen, and the cube and the words under it
            // still to be seen.
            const QRectF sheet = in_window(host.named("learn.cube.sheet"));
            INFO("the sheet is at " << sheet.x() << "," << sheet.y() << " " << sheet.width() << "x"
                                    << sheet.height());
            CHECK(window.contains(sheet));
            if (fits) {
                CHECK_FALSE(sheet.intersects(whole));
            }
        }
        // Side by side, the same height.
        for (std::size_t i = 0; i + 1 < kButtons.size(); i += 2) {
            INFO(kButtons.at(i).label);
            CHECK(host.named(kButtons.at(i).name)->height() ==
                  host.named(kButtons.at(i + 1).name)->height());
        }

        qsizetype made = 0;
        for (const Button& button : kButtons) {
            INFO(button.label);
            QQuickItem* item = host.named(button.name);
            CHECK(item->property("text").toString() == QString::fromLatin1(button.label));
            CHECK(window.contains(in_window(item)));
            // Under the cube, they are inside the room the cube was given.
            if (!place.sheet) {
                CHECK(whole.contains(in_window(item)));
            }
            app.click(button.name);
            REQUIRE(host.turned(++made));
            CHECK(host.seen().last() == QString::fromLatin1(button.move));
        }

        // Put away again: from the sheet by its own button, and always by the
        // one that brought them up.
        if (place.sheet) {
            app.click("learn.cube.buttons.close");
            CHECK_FALSE(host.shown("learn.cube.turn.U1"));
            app.click("learn.cube.buttons");
            app.settle();
            REQUIRE(host.shown("learn.cube.turn.U1"));
            CHECK(host.cube()->property("buttonsShown").toBool());
            app.click("learn.cube.buttons.close");
        } else {
            app.click("learn.cube.buttons");
        }
        CHECK_FALSE(host.shown("learn.cube.turn.U1"));
        CHECK_FALSE(host.cube()->property("buttonsShown").toBool());
    }
    expect_quiet();
}

TEST_CASE("keys turn the on-screen cube, and reach its buttons",
          "[system][learn][cube][keyboard]") {
    App& app = App::fresh(App::Start::elsewhere);
    static_cast<void>(cube::systest::take_qml_warnings());
    app.resize(cube::systest::kDesktop);
    {
        Host host(app, kLessonBoxWide);
        const auto tab_to = [&](const char* name) {
            for (int i = 0; i < 30 && app.focus_name() != QLatin1String(name); ++i) {
                app.key(Qt::Key_Tab);
            }
            CHECK(app.focus_name() == QLatin1String(name));
        };

        host.item()->forceActiveFocus();
        tab_to("learn.cube.area");
        // With the keyboard on it, the cube says which keys.
        CHECK(host.words().startsWith(QStringLiteral("Keys:")));

        const std::array<std::pair<Qt::Key, const char*>, 6> keys = {{{Qt::Key_U, "U"},
                                                                      {Qt::Key_D, "D"},
                                                                      {Qt::Key_L, "L"},
                                                                      {Qt::Key_R, "R"},
                                                                      {Qt::Key_F, "F"},
                                                                      {Qt::Key_B, "B"}}};
        qsizetype made = 0;
        for (const auto& [key, side] : keys) {
            INFO(side);
            app.key(key);
            REQUIRE(host.turned(++made));
            CHECK(host.seen().last() == QString::fromLatin1(side) + "1");
            app.key(key, Qt::ShiftModifier);
            REQUIRE(host.turned(++made));
            CHECK(host.seen().last() == QString::fromLatin1(side) + "3");
        }
        // A shortcut is not a turn.
        app.key(Qt::Key_R, Qt::ControlModifier);
        app.pump(100);
        CHECK(host.seen().size() == made);

        // An arrow held down looks round; let go, and the cube comes back.
        QTest::keyPress(&app.window(), Qt::Key_Left);
        app.pump(40);
        CHECK(host.view()->property("dragYaw").toDouble() > 45.0);
        QTest::keyRelease(&app.window(), Qt::Key_Left);
        CHECK(app.wait_for([&]() { return host.view()->property("dragYaw").toDouble() == 0.0; }));
        CHECK(host.seen().size() == made);

        // The buttons, by keyboard: the keyboard goes to them as they come up.
        tab_to("learn.cube.buttons");
        app.press_focused(Qt::Key_Space);
        app.settle();
        CHECK(app.focus_name() == QStringLiteral("learn.cube.buttons.close"));
        tab_to("learn.cube.turn.R1");
        app.press_focused();
        REQUIRE(host.turned(++made));
        CHECK(host.seen().last() == QStringLiteral("R1"));
        // The cube's keys work from here too.
        app.key(Qt::Key_U);
        REQUIRE(host.turned(++made));
        CHECK(host.seen().last() == QStringLiteral("U1"));
        // Esc puts the buttons away and the keyboard back where it was.
        app.key(Qt::Key_Escape);
        CHECK_FALSE(host.shown("learn.cube.turn.U1"));
        CHECK(app.focus_name() == QStringLiteral("learn.cube.buttons"));
    }
    expect_quiet();
}

TEST_CASE("a screen reader finds the on-screen cube and turns it",
          "[system][learn][cube][accessibility]") {
    App& app = App::fresh(App::Start::elsewhere);
    static_cast<void>(cube::systest::take_qml_warnings());
    app.resize(cube::systest::kPhone);
    {
        Host host(app, kLessonBoxNarrow);

        QQuickItem* area = host.named("learn.cube.area");
        CHECK(reader_sees(area)->role() == QAccessible::Graphic);
        CHECK(reader_sees(area)->text(QAccessible::Name) == QStringLiteral("Cube on screen"));
        CHECK(reader_sees(area)->text(QAccessible::Description).contains("turn buttons"));
        CHECK(reader_sees(area)->state().focusable);

        QQuickItem* toggle = host.named("learn.cube.buttons");
        CHECK(reader_sees(toggle)->role() == QAccessible::Button);
        CHECK(reader_sees(toggle)->text(QAccessible::Name) == QStringLiteral("Show turn buttons"));
        reader_presses(app, toggle);
        app.settle();
        CHECK(reader_sees(toggle)->text(QAccessible::Name) == QStringLiteral("Hide turn buttons"));

        qsizetype made = 0;
        for (const Button& button : kButtons) {
            INFO(button.label);
            QQuickItem* item = host.named(button.name);
            CHECK(reader_sees(item)->role() == QAccessible::Button);
            CHECK(reader_sees(item)->text(QAccessible::Name) == QString::fromLatin1(button.label));
            reader_presses(app, item);
            REQUIRE(host.turned(++made));
            CHECK(host.seen().last() == QString::fromLatin1(button.move));
            // And is told what happened.
            CHECK(host.named("learn.cube.voice")->property("lastSaid").toString() ==
                  QString::fromLatin1(button.label));
        }

        // Pressing the cube itself brings the buttons up and puts them away.
        reader_presses(app, area);
        CHECK_FALSE(host.shown("learn.cube.turn.U1"));
        reader_presses(app, area);
        app.settle();
        CHECK(host.shown("learn.cube.turn.U1"));
    }
    expect_quiet();
}

TEST_CASE("a turn that is asked for has an arrow along its layer", "[system][learn][cube]") {
    App& app = App::fresh(App::Start::elsewhere);
    static_cast<void>(cube::systest::take_qml_warnings());
    app.resize(cube::systest::kPhone);
    {
        Host host(app, kFullWidth);
        CHECK_FALSE(host.shown("learn.cube.arrow"));
        host.cube()->setProperty("asked", QStringLiteral("U1"));
        app.settle();
        REQUIRE(host.shown("learn.cube.arrow"));

        // A script's list comes back wrapped up.
        const auto plain = [](const QVariant& value) {
            return value.userType() == qMetaTypeId<QJSValue>() ? value.value<QJSValue>().toVariant()
                                                               : value;
        };
        // The arrow is drawn on the cube as the 3D view draws it, held still.
        const auto point = [&](const char* by, double x, double y, double z) {
            QVariant result;
            REQUIRE(QMetaObject::invokeMethod(host.cube(), by, Q_RETURN_ARG(QVariant, result),
                                              Q_ARG(QVariant, QVariant(QVariantList{x, y, z}))));
            return plain(result);
        };
        for (const auto& [x, y, z] : {std::array{0.86, 0.67, 1.0}, std::array{-0.86, 0.67, 1.0},
                                      std::array{0.67, -0.86, 1.0}}) {
            const QVariantList still = point("projectStill", x, y, z).toList();
            const QPointF drawn = point("project", x, y, z).toPointF();
            REQUIRE(still.size() == 2);
            CHECK(std::abs(still[0].toDouble() - drawn.x()) < 1.5);
            CHECK(std::abs(still[1].toDouble() - drawn.y()) < 1.5);
        }

        // Each turn's arrow goes the way its words say: from its tail to its
        // head, across the front of the cube.
        const auto ends = [&](const char* move) {
            QVariant result;
            REQUIRE(QMetaObject::invokeMethod(host.cube(), "arrowPoints",
                                              Q_RETURN_ARG(QVariant, result),
                                              Q_ARG(QVariant, QString::fromLatin1(move))));
            const QVariantList points = plain(result).toList();
            REQUIRE(points.size() >= 2);
            const QVariantList tail = points.first().toList();
            const QVariantList head = points.last().toList();
            return std::array<double, 4>{tail[0].toDouble(), tail[1].toDouble(), head[0].toDouble(),
                                         head[1].toDouble()};
        };
        const auto left = ends("U1");
        CHECK((left[2] < left[0] && left[1] > 0.0 && left[3] == left[1]));
        const auto right = ends("U3");
        CHECK((right[2] > right[0] && right[1] > 0.0));
        const auto up = ends("R1");
        CHECK((up[3] > up[1] && up[0] > 0.0 && up[2] == up[0]));
        const auto down = ends("R3");
        CHECK((down[3] < down[1] && down[0] > 0.0));
        const auto left_up = ends("L3");
        CHECK((left_up[3] > left_up[1] && left_up[0] < 0.0));
        const auto bottom_left = ends("D3");
        CHECK((bottom_left[2] < bottom_left[0] && bottom_left[1] < 0.0));

        // The layer asked for leans the way it goes.
        CHECK(host.view()->property("guideFace").toString() == "U");
        // Asked for or not, a swipe turns what it turns; the arrow is gone
        // while the finger is down.
        const QPoint from = host.at(2.0 / 3.0, -0.4, 1);
        QTest::mousePress(&app.window(), Qt::LeftButton, Qt::NoModifier, from);
        app.pump(40);
        CHECK_FALSE(host.shown("learn.cube.arrow"));
        QTest::mouseRelease(&app.window(), Qt::LeftButton, Qt::NoModifier, from);
        app.pump(40);
        mouse_swipe(app, from, host.at(2.0 / 3.0, 0.55, 1));
        REQUIRE(host.turned(1));
        CHECK(host.seen() == QStringList{QStringLiteral("R1")});

        host.cube()->setProperty("asked", QString());
        app.settle();
        CHECK_FALSE(host.shown("learn.cube.arrow"));
    }
    expect_quiet();
}

// Not a test: pictures of the cube to look at, in the folder the system tests
// write theirs to. cube_system_tests "[cube-shot]"
TEST_CASE("pictures of the on-screen cube", "[.cube-shot]") {
    App& app = App::fresh(App::Start::elsewhere, App::Scene3D::full);
    for (const QString& theme : {QStringLiteral("light"), QStringLiteral("dark")}) {
        app.set_theme(theme);
        app.resize(cube::systest::kPhone);
        {
            Host host(app, kLessonBoxNarrow);
            app.shot("cube-phone-lesson-" + theme);
            // Part-way through a swipe: the top layer in hand.
            const QPoint from = host.at(0.45, 2.0 / 3.0, 1);
            const QPoint part = host.at(0.0, 2.0 / 3.0, 1);
            QTest::mousePress(&app.window(), Qt::LeftButton, Qt::NoModifier, from);
            QTest::mouseMove(&app.window(), part);
            app.pump(150);
            app.shot("cube-phone-swiping-" + theme);
            QTest::mouseRelease(&app.window(), Qt::LeftButton, Qt::NoModifier, part);
            app.pump(600);
            app.shot("cube-phone-turned-" + theme);
            app.click("learn.cube.buttons");
            app.settle();
            app.park_pointer();
            app.shot("cube-phone-sheet-" + theme);
        }
        {
            Host host(app, kFullWidth);
            app.shot("cube-phone-full-" + theme);
            const QPoint from = host.at(2.0 / 3.0, -0.4, 1);
            const QPoint part = host.at(2.0 / 3.0, 0.1, 1);
            QTest::mousePress(&app.window(), Qt::LeftButton, Qt::NoModifier, from);
            QTest::mouseMove(&app.window(), part);
            app.pump(150);
            app.shot("cube-phone-full-swiping-" + theme);
            QTest::mouseRelease(&app.window(), Qt::LeftButton, Qt::NoModifier, part);
            app.pump(600);
            mouse_swipe(app, host.at(0, 0, 1), host.at(-0.6, 0, 1));
            app.shot("cube-phone-full-middle-" + theme);
        }
        {
            Host host(app, kWholeScreen);
            app.click("learn.cube.buttons");
            app.settle();
            app.park_pointer();
            app.shot("cube-phone-under-" + theme);
        }
        {
            Host host(app, kWholeScreen, 2);
            app.shot("cube-phone-2x2-" + theme);
            mouse_swipe(app, host.at(0.5, -0.45, 1), host.at(0.5, 0.55, 1));
            app.pump(600);
            app.shot("cube-phone-2x2-turned-" + theme);
        }
        app.resize(cube::systest::kDesktop);
        {
            Host host(app, kLessonBoxWide);
            host.item()->forceActiveFocus();
            for (int i = 0; i < 30 && app.focus_name() != QStringLiteral("learn.cube.area"); ++i) {
                app.key(Qt::Key_Tab);
            }
            app.shot("cube-wide-keyboard-" + theme);
            app.click("learn.cube.buttons");
            app.settle();
            // The pointer on a button: its layer leans the way it would go.
            QQuickItem* button = host.named("learn.cube.turn.R1");
            QTest::mouseMove(&app.window(), in_window(button).center().toPoint());
            app.pump(600);
            app.shot("cube-wide-sheet-hover-" + theme);
        }
    }
    app.set_theme(QStringLiteral("light"));
}
