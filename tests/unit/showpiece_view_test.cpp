// The showpiece cube - the one on the launch screen and the settings preview.
//
// It is meant to be seen from above: the top, the front and the right side in
// view, and still so however long it has been spinning. Tipped the other way
// it shows the underside, which is the dark side of the lighting and reads as
// a rendering fault; and a tilt that sits inside the idle spin comes round to
// the underside once in every turn.
//
// Cube3DView.qml and the two screens are loaded for real and read back the
// way cube_view_test.cpp does: from the directions the sides face in the
// scene, where a side faces the viewer when its z is positive.
#include <catch2/catch_test_macros.hpp>

#include "cube_view_reading.hpp"
#include "qml_test_app.hpp"

#include <cube/solver/cube.hpp>

#include <QMetaObject>
#include <QQmlComponent>
#include <QQmlEngine>
#include <QQuickItem>
#include <QSizeF>
#include <QString>

#include <algorithm>
#include <memory>
#include <vector>

using cube::solver::Face;
using cube::test::side_direction;
using cube::test::wait_for;

namespace {

[[nodiscard]] std::unique_ptr<QQuickItem> load(const char* type) {
    QQmlComponent component(&cube::test::qml_engine());
    component.loadFromModule("Cubeulator", type);
    if (component.isError()) {
        FAIL(component.errorString().toStdString());
    }
    std::unique_ptr<QQuickItem> item(qobject_cast<QQuickItem*>(component.create()));
    if (item == nullptr) {
        FAIL(component.errorString().toStdString());
    }
    return item;
}

// Every Cube3DView on `screen`, found among the items on show (a Loader's item is
// one of those, and no QObject child of the screen): the items that can say
// which way their sides face.
[[nodiscard]] std::vector<QQuickItem*> cubes_in(QQuickItem& screen) {
    std::vector<QQuickItem*> cubes;
    std::vector<QQuickItem*> look{&screen};
    while (!look.empty()) {
        QQuickItem* item = look.back();
        look.pop_back();
        if (item->metaObject()->indexOfMethod("sideDirections()") >= 0) {
            cubes.push_back(item);
        }
        const auto children = item->childItems();
        look.insert(look.end(), children.begin(), children.end());
    }
    return cubes;
}

// The screen at a size, with its cubes made: the launch screen makes them after its
// first frame, and each screen makes only the one its layout has room for.
[[nodiscard]] std::vector<QQuickItem*> cubes_at(QQuickItem& screen, double width, double height) {
    screen.setSize(QSizeF(width, height));
    if (screen.metaObject()->indexOfProperty("menuDrawn") >= 0) {
        screen.setProperty("menuDrawn", true);
    }
    REQUIRE(wait_for([&]() { return !cubes_in(screen).empty(); }));
    return cubes_in(screen);
}

constexpr double kNarrow = 390;
constexpr double kWide = 1000;

// Lets the cube finish settling into its viewpoint before it is read.
void settle(QQuickItem* cube) {
    REQUIRE(wait_for([&]() { return !cube->property("viewMoving").toBool(); }));
}

void check_top_front_and_right_in_view(QQuickItem* cube) {
    settle(cube);
    CHECK(side_direction(cube, Face::U).z > 0.3);
    CHECK(side_direction(cube, Face::F).z > 0.3);
    CHECK(side_direction(cube, Face::R).z > 0.3);
    CHECK(side_direction(cube, Face::D).z < -0.3);
    CHECK(side_direction(cube, Face::B).z < -0.3);
    CHECK(side_direction(cube, Face::L).z < -0.3);
}

// Spins the cube fast through more than half a turn and holds it to showing
// the top the whole way round.
void check_top_stays_in_view_while_spinning(QQuickItem* cube) {
    settle(cube);
    REQUIRE(cube->setProperty("autoRotate", true));
    REQUIRE(cube->setProperty("autoRotateSpeed", 20.0));

    double lowest_top = 1.0;
    double front_left = 1.0;
    double front_right = -1.0;
    const bool turned = wait_for(
        [&]() {
            lowest_top = std::min(lowest_top, side_direction(cube, Face::U).z);
            const double across = side_direction(cube, Face::F).x;
            front_left = std::min(front_left, across);
            front_right = std::max(front_right, across);
            // The front has swung from one side of the view to the other.
            return front_right - front_left > 1.9;
        },
        10'000);
    // A check that never saw the cube move would prove nothing.
    REQUIRE(turned);
    CHECK(lowest_top > 0.3);
}

}  // namespace

TEST_CASE("a cube left at its default tilt shows the top, the front and the right side",
          "[qml][showpiece]") {
    const auto cube = load("Cube3DView");
    cube->setProperty("autoRotate", false);
    check_top_front_and_right_in_view(cube.get());
}

TEST_CASE("the launch screen's cube shows the top, the front and the right side",
          "[qml][showpiece]") {
    // The narrow layout's cube and the wide layout's.
    for (const double width : {kNarrow, kWide}) {
        const auto screen = load("LaunchScreen");
        const auto cubes = cubes_at(*screen, width, 700);
        REQUIRE(cubes.size() == 1);
        check_top_front_and_right_in_view(cubes.front());
    }
}

TEST_CASE("the launch screen's cube keeps the top in view as it spins", "[qml][showpiece]") {
    for (const double width : {kNarrow, kWide}) {
        const auto screen = load("LaunchScreen");
        const auto cubes = cubes_at(*screen, width, 700);
        REQUIRE(cubes.size() == 1);
        check_top_stays_in_view_while_spinning(cubes.front());
    }
}

TEST_CASE("the settings preview's cube shows the top, the front and the right side",
          "[qml][showpiece]") {
    // Only the wide layout has the preview.
    const auto screen = load("SettingsScreen");
    const auto cubes = cubes_at(*screen, kWide, 700);
    REQUIRE(cubes.size() == 1);
    check_top_front_and_right_in_view(cubes.front());
    check_top_stays_in_view_while_spinning(cubes.front());
}
