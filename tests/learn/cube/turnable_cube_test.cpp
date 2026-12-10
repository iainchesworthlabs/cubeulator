// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
// The on-screen cube (TurnableCube.qml): which turn each swipe makes, what does
// not turn it, and what it says to whoever uses it.
//
// A swipe is given to it as the press, the moves and the release, at places on
// the cube it is asked for (cubePoint), and what happened is read back from the
// stickers in the scene and compared with the solver's own cube. That the places
// asked for are where the cube is drawn is the system test's to show
// (cube_system_test.cpp), which looks at the pixels.

#include <catch2/catch_test_macros.hpp>

#include "cube_view_reading.hpp"
#include "qml_test_app.hpp"

#include <cube/nxn/cube.hpp>
#include <cube/solver/cube.hpp>

#include <QColor>
#include <QJSValue>
#include <QMetaObject>
#include <QObject>
#include <QPointF>
#include <QQmlComponent>
#include <QQuickItem>
#include <QString>
#include <QStringList>
#include <QUrl>
#include <QVariant>

#include <array>
#include <memory>
#include <string>
#include <vector>

using cube::nxn::NCube;
using cube::solver::Color;
using cube::solver::Face;
using cube::solver::Move;
using cube::test::wait_for;

namespace {

constexpr auto kHarness = R"QML(
import QtQuick
import Cubeulator
TurnableCube {
    id: tried
    width: 320; height: 368
    property var log: []
    property int played: 0
    // Whether the handler asks to be shown the turn, as a lesson may.
    property bool echo: false
    // Turns to play one after another, each as the one before it lands, as a
    // drill sets a cube up.
    property var queue: []
    onTurned: (face, turns) => {
        log = log.concat([face + turns]);
        if (echo)
            tried.playMove(face, turns);
    }
    onMovePlayed: {
        played += 1;
        if (queue.length > 0) {
            const next = queue[0];
            queue = queue.slice(1);
            tried.playMove(next.charAt(0), Number(next.charAt(1)));
        }
    }
}
)QML";

// No translations are loaded here, so a string is its id. (The English is
// cube_system_test.cpp's.)
[[nodiscard]] QString said(const char* id) {
    return QString::fromLatin1(id);
}

struct Point3 {
    double x = 0;
    double y = 0;
    double z = 0;
};

[[nodiscard]] Point3 along(const Point3& from, const Point3& way, double far) {
    return {from.x + (way.x * far), from.y + (way.y * far), from.z + (way.z * far)};
}

// The cube's own directions: x to the right side, y to the top, z to the front.
constexpr Point3 kRight{1, 0, 0};
constexpr Point3 kLeft{-1, 0, 0};
constexpr Point3 kUp{0, 1, 0};
constexpr Point3 kDown{0, -1, 0};
constexpr Point3 kNearer{0, 0, 1};
constexpr Point3 kFarther{0, 0, -1};

class Turnable {
public:
    explicit Turnable(int size = 3) : size_(size) {
        QQmlComponent component(&cube::test::qml_engine());
        component.setData(kHarness, QUrl(QStringLiteral("qrc:/turnable_cube_test_harness.qml")));
        if (component.isError()) {
            FAIL(component.errorString().toStdString());
        }
        item_.reset(qobject_cast<QQuickItem*>(component.create()));
        if (item_ == nullptr) {
            FAIL(component.errorString().toStdString());
        }
        if (size != 3) {
            set("size", size);
        }
    }

    void set(const char* name, const QVariant& value) { REQUIRE(item_->setProperty(name, value)); }
    [[nodiscard]] QVariant get(const char* name) const { return item_->property(name); }
    [[nodiscard]] QObject* item() const { return item_.get(); }
    [[nodiscard]] QObject* view() const { return qvariant_cast<QObject*>(get("cube")); }
    [[nodiscard]] QStringList log() const { return get("log").toStringList(); }
    [[nodiscard]] int played() const { return get("played").toInt(); }
    [[nodiscard]] QString words() const { return get("words").toString(); }
    [[nodiscard]] bool turning() const { return get("turning").toBool(); }

    [[nodiscard]] QQuickItem* area() const {
        for (QQuickItem* child : item_->childItems()) {
            if (child->objectName() == QStringLiteral("learn.cube.area")) {
                return child;
            }
        }
        FAIL("the cube has no area");
        return nullptr;
    }

    // Where a point of the cube is, as the area that takes the presses has it.
    [[nodiscard]] QPointF at(const Point3& point) const {
        QVariant result;
        REQUIRE(QMetaObject::invokeMethod(item_.get(), "cubePoint", Q_RETURN_ARG(QVariant, result),
                                          Q_ARG(QVariant, point.x), Q_ARG(QVariant, point.y),
                                          Q_ARG(QVariant, point.z)));
        return result.toPointF() - area()->position();
    }

    void call(const char* function, const QPointF& where) {
        REQUIRE(QMetaObject::invokeMethod(item_.get(), function, Q_ARG(QVariant, where.x()),
                                          Q_ARG(QVariant, where.y())));
    }
    void press(const QPointF& where) { call("press", where); }
    void drag(const QPointF& where) { call("drag", where); }
    void release(const QPointF& where) { call("release", where); }
    void cancel() { REQUIRE(QMetaObject::invokeMethod(item_.get(), "cancel")); }

    // A finger put on the cube at `from` and moved `far` half-edges of the cube
    // the way `way` points on it.
    void swipe(const Point3& from, const Point3& way, double far = 1.0) {
        const QPointF start = at(from);
        const QPointF end = at(along(from, way, far));
        press(start);
        drag(start + (end - start) / 2);
        drag(end);
        release(end);
    }

    bool play(const QString& face, int turns) {
        QVariant started;
        REQUIRE(QMetaObject::invokeMethod(item_.get(), "playMove", Q_RETURN_ARG(QVariant, started),
                                          Q_ARG(QVariant, face), Q_ARG(QVariant, turns)));
        return started.toBool();
    }

    void choose(const QString& move) {
        REQUIRE(QMetaObject::invokeMethod(item_.get(), "chooseTurn", Q_ARG(QVariant, move)));
    }

    [[nodiscard]] QString label(const QString& move) const {
        QVariant result;
        REQUIRE(QMetaObject::invokeMethod(item_.get(), "labelFor", Q_RETURN_ARG(QVariant, result),
                                          Q_ARG(QVariant, move)));
        return result.toString();
    }

    [[nodiscard]] NCube solved() const { return NCube::solved(size_).value(); }

    void paint(const NCube& cube) {
        set("faceletColors",
            QVariant::fromValue(cube::test::painting(cube::test::qml_engine(), cube,
                                                     [](Color colour) { return themed(colour); })));
    }

    // Whether the stickers in the scene are `cube`'s, in the lessons' colours.
    [[nodiscard]] bool shows(const NCube& cube) const {
        return cube::test::shows(view(), cube, [](Color colour) { return themed(colour); });
    }

    // Everything has finished moving.
    [[nodiscard]] bool settle() const {
        return wait_for(
            [this]() { return !turning() && view()->property("turnAngle").toDouble() == 0.0; });
    }

    [[nodiscard]] static QColor themed(Color colour) {
        QObject* theme =
            cube::test::qml_engine().singletonInstance<QObject*>("Cubeulator", "Theme");
        const auto read = [theme](const char* name) {
            return theme->property(name).value<QColor>();
        };
        // Theme's sticker colours are named for a cube held white on top.
        switch (colour) {
            case Color::White:
                return read("faceU");
            case Color::Yellow:
                return read("faceD");
            case Color::Green:
                return read("faceF");
            case Color::Blue:
                return read("faceB");
            case Color::Orange:
                return read("faceL");
            case Color::Red:
                return read("faceR");
        }
        return {};
    }

private:
    int size_;
    std::unique_ptr<QQuickItem> item_;
};

struct Swipe {
    const char* what;
    Point3 from;
    Point3 way;
    Move turn;
    const char* said;
};

// Every layer, both ways, from each side of the cube that is in view. `out` is
// how far from the middle the outer stickers are: two thirds of the way on a
// 3x3, half way on a 2x2.
[[nodiscard]] std::vector<Swipe> swipes(double out) {
    const auto front = [](double x, double y) { return Point3{x, y, 1}; };
    const auto top = [](double x, double z) { return Point3{x, 1, z}; };
    const auto side = [](double y, double z) { return Point3{1, y, z}; };
    // A little off the middle, where a sticker in the middle of a row is: on a
    // 3x3 the middle, on a 2x2 one side of the join.
    const double in = out > 0.6 ? 0.0 : out;
    return {
        {"front, top row, left", front(in, out), kLeft, {Face::U, 1}, "U1"},
        {"front, top row, right", front(in, out), kRight, {Face::U, 3}, "U3"},
        {"front, bottom row, left", front(in, -out), kLeft, {Face::D, 3}, "D3"},
        {"front, bottom row, right", front(in, -out), kRight, {Face::D, 1}, "D1"},
        {"front, right column, up", front(out, in), kUp, {Face::R, 1}, "R1"},
        {"front, right column, down", front(out, in), kDown, {Face::R, 3}, "R3"},
        {"front, left column, up", front(-out, in), kUp, {Face::L, 3}, "L3"},
        {"front, left column, down", front(-out, in), kDown, {Face::L, 1}, "L1"},
        {"top, front row, right", top(in, out), kRight, {Face::F, 1}, "F1"},
        {"top, front row, left", top(in, out), kLeft, {Face::F, 3}, "F3"},
        {"top, back row, right", top(in, -out), kRight, {Face::B, 3}, "B3"},
        {"top, back row, left", top(in, -out), kLeft, {Face::B, 1}, "B1"},
        {"top, right column, away", top(out, in), kFarther, {Face::R, 1}, "R1"},
        {"top, right column, nearer", top(out, in), kNearer, {Face::R, 3}, "R3"},
        {"top, left column, away", top(-out, in), kFarther, {Face::L, 3}, "L3"},
        {"top, left column, nearer", top(-out, in), kNearer, {Face::L, 1}, "L1"},
        {"right side, top row, away", side(out, in), kFarther, {Face::U, 3}, "U3"},
        {"right side, top row, nearer", side(out, in), kNearer, {Face::U, 1}, "U1"},
        {"right side, bottom row, away", side(-out, in), kFarther, {Face::D, 1}, "D1"},
        {"right side, bottom row, nearer", side(-out, in), kNearer, {Face::D, 3}, "D3"},
        {"right side, front column, up", side(in, out), kUp, {Face::F, 3}, "F3"},
        {"right side, front column, down", side(in, out), kDown, {Face::F, 1}, "F1"},
        {"right side, back column, up", side(in, -out), kUp, {Face::B, 1}, "B1"},
        {"right side, back column, down", side(in, -out), kDown, {Face::B, 3}, "B3"},
    };
}

}  // namespace

TEST_CASE("an unpainted cube you can turn is solved, yellow on top and green in front",
          "[qml][learn][cube]") {
    Turnable three;
    CHECK(three.shows(three.solved()));

    Turnable two(2);
    CHECK(two.shows(two.solved()));
}

TEST_CASE("a swipe turns the layer under it, the way the finger goes", "[qml][learn][cube]") {
    for (const int size : {3, 2}) {
        Turnable cube(size);
        for (const Swipe& swipe : swipes(size == 3 ? 2.0 / 3.0 : 0.5)) {
            INFO(size << "x" << size << ": " << swipe.what);
            // A new painting puts every layer back.
            cube.paint(cube.solved());
            cube.set("log", QVariantList());
            cube.swipe(swipe.from, swipe.way);
            REQUIRE(cube.settle());
            CHECK(cube.log() == QStringList{QString::fromLatin1(swipe.said)});
            NCube expected = cube.solved();
            expected.apply(swipe.turn);
            CHECK(cube.shows(expected));
        }
    }
}

TEST_CASE("while it is swiped the layer follows the finger and is named", "[qml][learn][cube]") {
    Turnable cube;
    const Point3 from{0, 2.0 / 3.0, 1};
    const QPointF start = cube.at(from);
    const QPointF part = cube.at(along(from, kLeft, 0.5));

    cube.press(start);
    cube.drag(part);
    CHECK(cube.words() == said("learn.say.topLeft"));
    const double angle = cube.view()->property("turnAngle").toDouble();
    CHECK(angle < -5.0);
    CHECK(angle > -90.0);
    // The layer in hand is the top one.
    const QVariantMap held = cube.view()->property("heldLayer").toMap();
    CHECK(held.value("axis").toString() == QStringLiteral("y"));
    CHECK(held.value("layer").toInt() == 1);
    CHECK(cube.log().isEmpty());

    // Further the other way, past where it began, it would turn the other way.
    cube.drag(cube.at(along(from, kRight, 0.5)));
    CHECK(cube.words() == said("learn.say.topRight"));
    CHECK(cube.view()->property("turnAngle").toDouble() > 5.0);

    cube.release(cube.at(along(from, kRight, 1.0)));
    REQUIRE(cube.settle());
    CHECK(cube.log() == QStringList{QStringLiteral("U3")});
    // Once made it is called what was done, not what to do.
    CHECK(cube.words() == QStringLiteral("learn.cube.did"));
}

TEST_CASE("a tap, a short swipe and a swipe taken back turn nothing", "[qml][learn][cube]") {
    Turnable cube;
    const Point3 from{2.0 / 3.0, 0, 1};

    cube.press(cube.at(from));
    cube.release(cube.at(from));
    REQUIRE(cube.settle());

    // Far enough to take hold of the layer, and not far enough to turn it.
    cube.swipe(from, kUp, 0.2);
    REQUIRE(cube.settle());

    // Out, and back to where it began.
    cube.press(cube.at(from));
    cube.drag(cube.at(along(from, kUp, 1.0)));
    cube.drag(cube.at(from));
    cube.release(cube.at(from));
    REQUIRE(cube.settle());

    // Taken away part-way, as by a call coming in.
    cube.press(cube.at(from));
    cube.drag(cube.at(along(from, kUp, 1.0)));
    cube.cancel();
    cube.release(cube.at(along(from, kUp, 1.0)));
    REQUIRE(cube.settle());

    CHECK(cube.log().isEmpty());
    CHECK(cube.shows(cube.solved()));
}

TEST_CASE("the middle layer does not turn, and the cube says so", "[qml][learn][cube]") {
    Turnable cube;
    cube.swipe({0, 0, 1}, kLeft);
    CHECK(cube.words() == QStringLiteral("learn.cube.middle"));
    cube.swipe({0, 0, 1}, kUp);
    // The middle column, from a sticker of the top row.
    cube.swipe({0, 2.0 / 3.0, 1}, kDown);
    REQUIRE(cube.settle());
    CHECK(cube.log().isEmpty());
    CHECK(cube.shows(cube.solved()));

    // The layers that turn are given more than their share: a finger on the
    // upper part of a middle sticker means the top.
    cube.swipe({0, 0.27, 1}, kLeft);
    REQUIRE(cube.settle());
    CHECK(cube.log() == QStringList{QStringLiteral("U1")});
}

TEST_CASE("a drag beside the cube looks round it and turns nothing", "[qml][learn][cube]") {
    Turnable cube;
    const QPointF corner(4, 4);
    cube.press(corner);
    cube.drag(corner + QPointF(80, 30));
    CHECK(cube.view()->property("dragYaw").toDouble() > 20.0);
    CHECK(cube.view()->property("dragPitch").toDouble() > 5.0);
    // Even across the cube: it is where the drag began that counts.
    cube.drag(cube.at({0, 0, 1}));
    cube.release(cube.at({0, 0, 1}));
    CHECK(wait_for([&]() {
        return cube.view()->property("dragYaw").toDouble() == 0.0 &&
               cube.view()->property("dragPitch").toDouble() == 0.0;
    }));
    CHECK(cube.log().isEmpty());
    CHECK(cube.shows(cube.solved()));
}

TEST_CASE("the learner's turn is shown once, whether or not its handler asks to see it",
          "[qml][learn][cube]") {
    for (const bool echo : {false, true}) {
        INFO("the handler calls playMove: " << echo);
        Turnable cube;
        cube.set("echo", echo);
        cube.choose(QStringLiteral("R1"));
        REQUIRE(cube.settle());
        // Long enough for a second turn to have started, had there been one.
        CHECK_FALSE(wait_for([&]() { return cube.turning(); }, 100));
        CHECK(cube.log() == QStringList{QStringLiteral("R1")});
        // Whoever asked to see it is told that they have.
        CHECK(cube.played() == (echo ? 1 : 0));
        NCube expected = cube.solved();
        expected.apply(Move{Face::R, 1});
        CHECK(cube.shows(expected));
    }
}

TEST_CASE("a turn the app plays is shown, and is not the learner's", "[qml][learn][cube]") {
    for (const int size : {3, 2}) {
        INFO(size << "x" << size);
        Turnable cube(size);
        NCube expected = cube.solved();
        int played = 0;
        for (const Move move : cube::test::all_moves()) {
            REQUIRE(cube.play(cube::test::letter(move.face), move.turns));
            REQUIRE(wait_for([&]() { return cube.played() > played; }));
            played = cube.played();
            expected.apply(move);
            REQUIRE(cube.shows(expected));
        }
        CHECK(played == 18);
        CHECK(cube.log().isEmpty());
    }
}

TEST_CASE("turns the app plays one as the last lands are all played", "[qml][learn][cube]") {
    Turnable cube;
    cube.set("queue",
             QStringList{QStringLiteral("R1"), QStringLiteral("U3"), QStringLiteral("F2")});
    REQUIRE(cube.play(QStringLiteral("U"), 1));
    REQUIRE(wait_for([&]() { return cube.played() == 4; }));
    REQUIRE(cube.settle());
    NCube expected = cube.solved();
    for (const Move move :
         {Move{Face::U, 1}, Move{Face::R, 1}, Move{Face::U, 3}, Move{Face::F, 2}}) {
        expected.apply(move);
    }
    CHECK(cube.shows(expected));
    CHECK(cube.log().isEmpty());
}

TEST_CASE("the learner's turns wait while the app turns the cube", "[qml][learn][cube]") {
    Turnable cube;
    REQUIRE(cube.play(QStringLiteral("U"), 1));
    CHECK(cube.turning());
    cube.choose(QStringLiteral("R1"));
    cube.swipe({2.0 / 3.0, 0, 1}, kUp);
    REQUIRE(wait_for([&]() { return cube.played() == 1; }));
    REQUIRE(cube.settle());
    CHECK(cube.log().isEmpty());
    NCube expected = cube.solved();
    expected.apply(Move{Face::U, 1});
    CHECK(cube.shows(expected));
}

TEST_CASE("turns made one on top of another all land, in order", "[qml][learn][cube]") {
    Turnable cube;
    cube.choose(QStringLiteral("U1"));
    cube.choose(QStringLiteral("R1"));
    cube.swipe({0, -2.0 / 3.0, 1}, kRight);
    REQUIRE(cube.settle());
    CHECK(cube.log() ==
          QStringList{QStringLiteral("U1"), QStringLiteral("R1"), QStringLiteral("D1")});
    NCube expected = cube.solved();
    expected.apply(Move{Face::U, 1});
    expected.apply(Move{Face::R, 1});
    expected.apply(Move{Face::D, 1});
    CHECK(cube.shows(expected));
}

TEST_CASE("a new painting is a new cube to turn", "[qml][learn][cube]") {
    Turnable cube;
    NCube scrambled = cube.solved();
    for (const Move move : {Move{Face::R, 1}, Move{Face::F, 3}, Move{Face::D, 2}}) {
        scrambled.apply(move);
    }
    cube.paint(scrambled);
    CHECK(cube.shows(scrambled));

    cube.swipe({2.0 / 3.0, 0, 1}, kUp);
    REQUIRE(cube.settle());
    NCube turned = scrambled;
    turned.apply(Move{Face::R, 1});
    CHECK(cube.shows(turned));

    // Painted again as it was, in the middle of a turn: the turn is gone.
    cube.choose(QStringLiteral("U1"));
    cube.paint(scrambled);
    REQUIRE(cube.settle());
    CHECK(cube.shows(scrambled));
    CHECK(cube.log() == QStringList{QStringLiteral("R1")});

    // And with no painting, the solved cube again.
    cube.set("faceletColors", QVariant::fromValue(QJSValue(QJSValue::NullValue)));
    CHECK(cube.shows(cube.solved()));
}

TEST_CASE("the layer of the button being looked at leans, until the buttons go",
          "[qml][learn][cube]") {
    Turnable cube;
    cube.set("buttonsShown", true);
    REQUIRE(QMetaObject::invokeMethod(cube.item(), "pointAt", Q_ARG(QVariant, "R1"),
                                      Q_ARG(QVariant, true)));
    CHECK(wait_for([&]() { return cube.view()->property("nudging").toBool(); }));
    CHECK(cube.view()->property("guideFace").toString() == QStringLiteral("R"));

    cube.set("buttonsShown", false);
    CHECK(wait_for([&]() { return !cube.view()->property("nudging").toBool(); }));
    REQUIRE(cube.settle());
    CHECK(cube.shows(cube.solved()));
    CHECK(cube.log().isEmpty());
}

TEST_CASE("only a turn of a side is played", "[qml][learn][cube]") {
    Turnable cube;
    CHECK_FALSE(cube.play(QStringLiteral("M"), 1));
    CHECK_FALSE(cube.play(QStringLiteral("UD"), 1));
    CHECK_FALSE(cube.play(QStringLiteral("U"), 0));
    CHECK_FALSE(cube.play(QStringLiteral("U"), 4));
    CHECK_FALSE(cube.play(QString(), 1));
    CHECK_FALSE(cube.turning());
}

TEST_CASE("each turn is said as the lessons say it", "[qml][learn][cube]") {
    const Turnable cube;
    const std::array<std::pair<const char*, const char*>, 18> words = {{
        {"U1", "learn.say.topLeft"},
        {"U3", "learn.say.topRight"},
        {"R1", "learn.say.rightUp"},
        {"R3", "learn.say.rightDown"},
        {"L3", "learn.say.leftUp"},
        {"L1", "learn.say.leftDown"},
        {"D3", "learn.say.bottomLeft"},
        {"D1", "learn.say.bottomRight"},
        {"F1", "learn.say.frontClockwise"},
        {"F3", "learn.say.frontAnticlockwise"},
        // The back as it is seen from the front: clockwise from behind is not.
        {"B1", "learn.say.backAnticlockwise"},
        {"B3", "learn.say.backClockwise"},
        // A half turn is two times, whichever way.
        {"U2", "learn.say.topTwice"},
        {"D2", "learn.say.bottomTwice"},
        {"L2", "learn.say.leftTwice"},
        {"R2", "learn.say.rightTwice"},
        {"F2", "learn.say.frontTwice"},
        {"B2", "learn.say.backTwice"},
    }};
    for (const auto& [move, id] : words) {
        INFO(move);
        CHECK(cube.label(QString::fromLatin1(move)) == said(id));
    }
}
