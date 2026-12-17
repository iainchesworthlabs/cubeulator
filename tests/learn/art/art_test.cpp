// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
// The lesson drawings and the learner card pictures.
//
// The drawings teach, so what is in them is held against the solver's own cube:
// every sticker is where the drawing's moves put it, each situation is the one
// its lesson describes (and the pattern the lesson names deals with it), and
// each strip shows its pattern's turns, with every arrow going the way the
// lesson's words say. The rest is that everything paints without complaint, and
// that no two of the twelve pictures share a shape.
//
// The last case, hidden, makes the contact sheets the pictures are approved
// from: see "The contact sheets" at the bottom.
#include <catch2/catch_test_macros.hpp>

#include "qml_test_app.hpp"

#include <cube/nxn/cube.hpp>
#include <cube/solver/cube.hpp>
#include <cube/solver/notation.hpp>

#include <QtQml/qqml.h>
#include <QColor>
#include <QCoreApplication>
#include <QDir>
#include <QElapsedTimer>
#include <QImage>
#include <QJSValue>
#include <QPainter>
#include <QQmlComponent>
#include <QQmlContext>
#include <QQmlProperty>
#include <QQuickItem>
#include <QQuickWindow>
#include <QSGRendererInterface>
#include <QString>
#include <QStringList>
#include <QUrl>
#include <QVariant>
#include <QtGlobal>

#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdlib>
#include <memory>
#include <set>
#include <string>
#include <vector>

using cube::solver::Color;
using cube::solver::Cube;
using cube::solver::Face;

namespace {

// Every name LessonArt.qml lists.
constexpr std::array kDrawings = {
    "pieces",       "daisy",       "whiteCross", "cornerAbove",   "tGoesLeft",    "tGoesRight",
    "yellowDot",    "yellowL",     "yellowLine", "yellowPlus",    "matchingPair", "twistedCorner",
    "lift",         "slideRight",  "slideLeft",  "door",          "fish",         "chase",
    "twist",        "lessonDone",  "courseDone", "pieceCentre",   "pieceEdge",    "pieceCorner",
    "whiteOnRight", "whiteOnLeft", "whiteAtTop", "whiteAtBottom", "whiteUnder",   "crossUnder",
    "crossWrong",   "lineUp",      "turnTwice",
};

constexpr std::array kAnimals = {
    "Fox",  "Frog",    "Owl",    "Cat",   "Dog", "Rabbit",
    "Lion", "Penguin", "Turtle", "Whale", "Bee", "Octopus",
};

[[nodiscard]] QObject& singleton(const char* name) {
    QObject* found = cube::test::qml_engine().singletonInstance<QObject*>("Cubeulator", name);
    REQUIRE(found != nullptr);
    return *found;
}

// A setting, for the length of a case, then put back: the store is the one the
// whole QML test run shares.
class Setting {
public:
    Setting(const char* name, const QString& value)
        : name_(name), previous_(singleton("SettingsState").property(name)) {
        REQUIRE(singleton("SettingsState").setProperty(name_, value));
    }
    ~Setting() { singleton("SettingsState").setProperty(name_, previous_); }
    Setting(const Setting&) = delete;
    Setting& operator=(const Setting&) = delete;

private:
    const char* name_;
    QVariant previous_;
};

[[nodiscard]] std::unique_ptr<QQuickItem> create(const QString& qml) {
    QQmlComponent component(&cube::test::qml_engine());
    component.setData(qml.toUtf8(), QUrl(QStringLiteral("qrc:/art_test_harness.qml")));
    INFO(component.errorString().toStdString());
    std::unique_ptr<QObject> object(component.create());
    REQUIRE(object != nullptr);
    auto* item = qobject_cast<QQuickItem*>(object.get());
    REQUIRE(item != nullptr);
    object.release();
    return std::unique_ptr<QQuickItem>(item);
}

[[nodiscard]] std::unique_ptr<QQuickItem> lesson_art(const QString& drawing, int size = 3) {
    return create(QStringLiteral("import QtQuick\nimport Cubeulator\n"
                                 "LessonArt { width: 320; height: 200; drawing: \"%1\"; "
                                 "cubeSize: %2 }")
                      .arg(drawing)
                      .arg(size));
}

[[nodiscard]] QVariant plain(const QVariant& value) {
    if (value.userType() == qMetaTypeId<QJSValue>()) {
        return value.value<QJSValue>().toVariant();
    }
    return value;
}

[[nodiscard]] QVariantMap scene_of(const QString& drawing, int size = 3) {
    const auto art = lesson_art(drawing, size);
    return plain(art->property("scene")).toMap();
}

[[nodiscard]] Face face_called(const QString& letter) {
    const auto move = cube::solver::parse_move(letter.toStdString());
    REQUIRE(move.has_value());
    return move->face;
}

[[nodiscard]] Color colour_called(const QString& name) {
    if (name == QLatin1String("White")) {
        return Color::White;
    }
    if (name == QLatin1String("Yellow")) {
        return Color::Yellow;
    }
    if (name == QLatin1String("Green")) {
        return Color::Green;
    }
    if (name == QLatin1String("Blue")) {
        return Color::Blue;
    }
    if (name == QLatin1String("Orange")) {
        return Color::Orange;
    }
    REQUIRE(name == QLatin1String("Red"));
    return Color::Red;
}

// A sticker of a drawing: the piece it is on (x from left to right, y up, z
// towards the learner), the side it faces, its colour and how it is shown.
struct Sticker {
    std::array<int, 3> pos{};
    QString side;
    Face face{};
    Color colour{};
    QString look;
    bool lifted = false;
};

[[nodiscard]] std::vector<Sticker> stickers_of(const QVariantMap& scene) {
    std::vector<Sticker> out;
    for (const QVariant& entry : scene.value("stickers").toList()) {
        const QVariantMap map = entry.toMap();
        const QVariantList pos = map.value("pos").toList();
        REQUIRE(pos.size() == 3);
        out.push_back({.pos = {pos[0].toInt(), pos[1].toInt(), pos[2].toInt()},
                       .side = map.value("face").toString(),
                       .face = face_called(map.value("face").toString()),
                       .colour = colour_called(map.value("colour").toString()),
                       .look = map.value("look").toString(),
                       .lifted = map.value("lifted").toBool()});
    }
    return out;
}

// Where a sticker is in cube::nxn::NCube's numbering, which at 3 is
// cube::solver::Cube's: U and D by (z, x), R and L by (-y, z), F and B by
// (-y, x).
[[nodiscard]] std::array<int, 2> row_and_column(const Sticker& sticker, int size) {
    const auto [x, y, z] = sticker.pos;
    const auto along = [size](int v) { return size == 3 ? v + 1 : (v + 1) / 2; };
    switch (sticker.face) {
        case Face::U:
        case Face::D:
            return {along(z), along(x)};
        case Face::R:
        case Face::L:
            return {along(-y), along(z)};
        case Face::F:
        case Face::B:
            return {along(-y), along(x)};
    }
    return {};
}

[[nodiscard]] Cube turned(Cube cube, const QString& moves) {
    if (moves.isEmpty()) {
        return cube;
    }
    const auto parsed = cube::solver::parse_algorithm(moves.toStdString());
    REQUIRE(parsed.has_value());
    for (const auto& move : *parsed) {
        cube = cube.apply(move);
    }
    return cube;
}

// The sticker at a facelet of the drawing.
[[nodiscard]] const Sticker& sticker_at(const std::vector<Sticker>& stickers, Face face, int row,
                                        int col, int size = 3) {
    const auto found = std::ranges::find_if(stickers, [&](const Sticker& s) {
        return s.face == face && row_and_column(s, size) == std::array<int, 2>{row, col};
    });
    REQUIRE(found != stickers.end());
    return *found;
}

[[nodiscard]] std::set<Color> piece_colours(const std::vector<Sticker>& stickers,
                                            const std::array<int, 3>& pos) {
    std::set<Color> colours;
    for (const Sticker& s : stickers) {
        if (s.pos == pos) {
            colours.insert(s.colour);
        }
    }
    return colours;
}

// Which top edges of `cube` have yellow on top, as a word of F, R, B and L.
[[nodiscard]] std::string yellow_edges(const Cube& cube) {
    std::string sides;
    for (const auto& [name, index] :
         {std::pair{'F', 7}, std::pair{'R', 5}, std::pair{'B', 1}, std::pair{'L', 3}}) {
        if (cube.at(Face::U, index) == Color::Yellow) {
            sides += name;
        }
    }
    return sides;
}

// Which sides' top edge is the colour of the side's centre.
[[nodiscard]] std::string matching_edges(const Cube& cube) {
    std::string sides;
    for (const auto& [name, face] : {std::pair{'F', Face::F}, std::pair{'R', Face::R},
                                     std::pair{'B', Face::B}, std::pair{'L', Face::L}}) {
        if (cube.at(face, 1) == cube.at(face, 4)) {
            sides += name;
        }
    }
    return sides;
}

// --- Rendering -------------------------------------------------------------

// Drawn in software: there is no display, and there need be no GPU.
void render_in_software() {
    QQuickWindow::setGraphicsApi(QSGRendererInterface::Software);
}

QStringList& complaints() {
    static QStringList list;
    return list;
}

// Collects what Qt warns of while it is alive: a script error in a drawing is a
// warning and a blank picture.
class Complaints {
public:
    Complaints() {
        complaints().clear();
        previous_ = qInstallMessageHandler(
            [](QtMsgType type, const QMessageLogContext&, const QString& message) {
                if (type == QtWarningMsg || type == QtCriticalMsg) {
                    complaints() << message;
                }
            });
    }
    ~Complaints() { qInstallMessageHandler(previous_); }
    Complaints(const Complaints&) = delete;
    Complaints& operator=(const Complaints&) = delete;

private:
    QtMessageHandler previous_ = nullptr;
};

void wait_a_moment(int milliseconds) {
    QElapsedTimer clock;
    clock.start();
    while (clock.elapsed() < milliseconds) {
        QCoreApplication::processEvents(QEventLoop::AllEvents, 10);
    }
}

// `item` drawn on a page of `page` colour.
[[nodiscard]] QImage picture_of(QQuickItem& item, const QColor& page) {
    QQuickWindow window;
    window.setColor(page);
    item.setParentItem(window.contentItem());
    // Windows makes no window narrower than its title bar needs, so the window
    // is never small, and the picture is cut out of it.
    constexpr int kSmallest = 200;
    window.resize(kSmallest, kSmallest);
    window.show();
    // A canvas paints once the scene graph is up, and shows in the frame after;
    // a page that lays itself out may grow in the meantime.
    QImage image;
    for (int frame = 0; frame < 3; ++frame) {
        window.resize(std::max(kSmallest, static_cast<int>(item.width())),
                      std::max(kSmallest, static_cast<int>(item.height())));
        wait_a_moment(60);
        image = window.grabWindow();
    }
    item.setParentItem(nullptr);
    const qreal scale = window.effectiveDevicePixelRatio();
    return image.copy(0, 0, qRound(item.width() * scale), qRound(item.height() * scale))
        .convertToFormat(QImage::Format_RGB32);
}

// Where the picture is not the page.
[[nodiscard]] std::vector<bool> silhouette(const QImage& image, const QColor& page) {
    std::vector<bool> out;
    out.reserve(static_cast<std::size_t>(image.width()) * static_cast<std::size_t>(image.height()));
    for (int y = 0; y < image.height(); ++y) {
        for (int x = 0; x < image.width(); ++x) {
            const QColor c = image.pixelColor(x, y);
            out.push_back(std::abs(c.red() - page.red()) + std::abs(c.green() - page.green()) +
                              std::abs(c.blue() - page.blue()) >
                          30);
        }
    }
    return out;
}

[[nodiscard]] double covered(const std::vector<bool>& shape) {
    return static_cast<double>(std::ranges::count(shape, true)) / static_cast<double>(shape.size());
}

const QColor kKeyColour(255, 0, 255);

}  // namespace

TEST_CASE("every sticker in a lesson drawing is where its moves put it", "[qml][learn][art]") {
    for (const char* drawing :
         {"daisy",         "whiteCross",   "cornerAbove", "tGoesLeft",  "tGoesRight",
          "yellowDot",     "yellowL",      "yellowLine",  "yellowPlus", "matchingPair",
          "twistedCorner", "whiteOnRight", "whiteOnLeft", "whiteAtTop", "whiteAtBottom",
          "whiteUnder",    "crossUnder",   "crossWrong",  "lineUp",     "turnTwice"}) {
        INFO(drawing);
        const QVariantMap scene = scene_of(drawing);
        const auto stickers = stickers_of(scene);
        REQUIRE(stickers.size() == 54);
        const Cube cube = turned(Cube::solved(), scene.value("notation").toString());
        CHECK(cube.is_solvable());
        for (const Sticker& s : stickers) {
            const auto [row, col] = row_and_column(s, 3);
            CHECK(s.colour == cube.at(s.face, row, col));
        }
    }
}

TEST_CASE("the drawings a 2x2 lesson shows are a 2x2 turned by the same moves",
          "[qml][learn][art]") {
    for (const char* drawing : {"cornerAbove", "twistedCorner"}) {
        INFO(drawing);
        const QVariantMap scene = scene_of(drawing, 2);
        const auto stickers = stickers_of(scene);
        REQUIRE(stickers.size() == 24);
        auto cube = cube::nxn::NCube::solved(2);
        REQUIRE(cube.has_value());
        const auto moves =
            cube::solver::parse_algorithm(scene.value("notation").toString().toStdString());
        REQUIRE(moves.has_value());
        cube->apply(*moves);
        for (const Sticker& s : stickers) {
            const auto [row, col] = row_and_column(s, 2);
            CHECK(s.colour == cube->at(s.face, row, col));
        }
    }
}

TEST_CASE("each lesson drawing shows the case its lesson describes", "[qml][learn][art]") {
    const Cube solved = Cube::solved();

    SECTION("the daisy: four white petals round the yellow centre") {
        const auto stickers = stickers_of(scene_of("daisy"));
        CHECK(sticker_at(stickers, Face::U, 1, 1).colour == Color::Yellow);
        for (const auto& [row, col] :
             {std::pair{0, 1}, std::pair{1, 0}, std::pair{1, 2}, std::pair{2, 1}}) {
            const Sticker& petal = sticker_at(stickers, Face::U, row, col);
            CHECK(petal.colour == Color::White);
            CHECK(petal.look == "colour");
        }
        CHECK(sticker_at(stickers, Face::U, 0, 0).look == "grey");
    }

    SECTION("the white cross, with every side matching its centre") {
        const QVariantMap scene = scene_of("whiteCross");
        CHECK(scene.value("end").toString() == "D");
        const auto stickers = stickers_of(scene);
        for (const Face side : {Face::F, Face::R, Face::B, Face::L}) {
            const Sticker& under = sticker_at(stickers, side, 2, 1);
            CHECK(under.colour == sticker_at(stickers, side, 1, 1).colour);
            CHECK(under.look == "colour");
        }
        for (const auto& [row, col] :
             {std::pair{0, 1}, std::pair{1, 0}, std::pair{1, 2}, std::pair{2, 1}}) {
            CHECK(sticker_at(stickers, Face::D, row, col).colour == Color::White);
            CHECK(sticker_at(stickers, Face::D, row, col).look == "colour");
        }
    }

    SECTION("a white corner above its space, which one Lift puts in") {
        const QVariantMap scene = scene_of("cornerAbove");
        const auto stickers = stickers_of(scene);
        CHECK(piece_colours(stickers, {1, 1, 1}) ==
              std::set{Color::White, Color::Green, Color::Orange});
        for (const Sticker& s : stickers) {
            CHECK((s.look == "space") == (s.pos == std::array{1, -1, 1}));
        }
        CHECK(turned(turned(solved, scene.value("notation").toString()), "R U R' U'") == solved);
    }

    SECTION("the upside-down T, going to the side of the colour on top") {
        struct Case {
            const char* drawing;
            Color on_top;
            const char* slide;
            int slot_x;
        };
        for (const Case& c : {Case{"tGoesRight", Color::Orange, "U R U' R' U' F' U F", 1},
                              Case{"tGoesLeft", Color::Red, "U' L' U L U F U' F'", -1}}) {
            INFO(c.drawing);
            const QVariantMap scene = scene_of(c.drawing);
            const auto stickers = stickers_of(scene);
            // The T: the front's middle column and bottom row are all green.
            for (const auto& [row, col] : {std::pair{0, 1}, std::pair{1, 1}, std::pair{2, 0},
                                           std::pair{2, 1}, std::pair{2, 2}}) {
                CHECK(sticker_at(stickers, Face::F, row, col).colour == Color::Green);
                CHECK(sticker_at(stickers, Face::F, row, col).look == "colour");
            }
            CHECK(sticker_at(stickers, Face::U, 2, 1).colour == c.on_top);
            CHECK(sticker_at(stickers, Face::U, 2, 1).look == "colour");
            for (const Sticker& s : stickers) {
                CHECK((s.look == "space") == (s.pos == std::array{c.slot_x, 0, 1}));
            }
            CHECK(turned(turned(solved, scene.value("notation").toString()), c.slide) == solved);
        }
    }

    SECTION("the four yellow shapes, each of which the Door takes one step on") {
        const auto shape = [&](const char* drawing) {
            return turned(solved, scene_of(drawing).value("notation").toString());
        };
        CHECK(yellow_edges(shape("yellowDot")).empty());
        // The L points to the back and the left, and the line goes left to right.
        CHECK(yellow_edges(shape("yellowL")) == "BL");
        CHECK(yellow_edges(shape("yellowLine")) == "RL");
        CHECK(yellow_edges(shape("yellowPlus")) == "FRBL");
        const char* door = "F R U R' U' F'";
        CHECK(yellow_edges(turned(shape("yellowDot"), door)).size() == 2);
        CHECK(yellow_edges(turned(shape("yellowL"), door)) == "RL");
        CHECK(yellow_edges(turned(shape("yellowLine"), door)) == "FRBL");
        // What is coloured on top is the shape and nothing else.
        for (const char* drawing : {"yellowDot", "yellowL", "yellowLine", "yellowPlus"}) {
            INFO(drawing);
            for (const Sticker& s : stickers_of(scene_of(drawing))) {
                if (s.face == Face::U) {
                    const bool edge_or_centre = s.pos[0] == 0 || s.pos[2] == 0;
                    CHECK((s.look == "colour") == (edge_or_centre && s.colour == Color::Yellow));
                }
            }
        }
    }

    SECTION("a matching pair at the back and right, which the Fish finishes") {
        const QVariantMap scene = scene_of("matchingPair");
        const Cube cube = turned(solved, scene.value("notation").toString());
        CHECK(yellow_edges(cube) == "FRBL");
        CHECK(matching_edges(cube) == "RB");
        QStringList framed = scene.value("matched").toStringList();
        framed.sort();
        CHECK(framed == QStringList{"B", "R"});
        CHECK(matching_edges(turned(cube, "R U R' U R U2 R' U")) == "FRBL");
    }

    SECTION("a corner that is home but twisted") {
        const auto stickers = stickers_of(scene_of("twistedCorner"));
        CHECK(piece_colours(stickers, {1, 1, 1}) ==
              std::set{Color::Yellow, Color::Green, Color::Orange});
        CHECK(sticker_at(stickers, Face::U, 2, 2).colour != Color::Yellow);
        // Two corners twisted and nothing else out of place, as a real cube can be.
        const Cube cube = turned(solved, scene_of("twistedCorner").value("notation").toString());
        int wrong = 0;
        for (const Face face : cube::solver::kAllFaces) {
            for (int i = 0; i < 9; ++i) {
                wrong += cube.at(face, i) == solved.at(face, i) ? 0 : 1;
            }
        }
        CHECK(wrong == 6);
    }

    SECTION(
        "the five places a white sticker can be, and the lesson's turns bring each to the top") {
        // learn.lesson.daisy.case*Do, in the notation: with the sticker facing
        // the learner, or underneath at the front.
        struct Case {
            const char* drawing;
            Face face;  // where the white sticker is
            int row;
            int col;
            const char* turns;
        };
        for (const Case& c :
             {Case{"whiteOnRight", Face::F, 1, 2, "R"}, Case{"whiteOnLeft", Face::F, 1, 0, "L'"},
              Case{"whiteAtTop", Face::F, 0, 1, "F R"},
              Case{"whiteAtBottom", Face::F, 2, 1, "F L'"},
              Case{"whiteUnder", Face::D, 2, 1, "F2"}}) {
            INFO(c.drawing);
            const QVariantMap scene = scene_of(c.drawing);
            const auto stickers = stickers_of(scene);
            const Sticker& white = sticker_at(stickers, c.face, c.row, c.col);
            CHECK(white.colour == Color::White);
            CHECK(white.look == "colour");
            // One edge is in colour, and the centres but the white one
            // underneath: one white to look for, and nothing else.
            Color other = Color::White;
            for (const Sticker& s : stickers) {
                const bool centre = std::ranges::count(s.pos, 0) == 2;
                CHECK((s.look == "colour") ==
                      ((centre && s.face != Face::D) || s.pos == white.pos));
                if (!centre && s.pos == white.pos && s.colour != Color::White) {
                    other = s.colour;
                }
            }
            REQUIRE(other != Color::White);
            REQUIRE(scene.value("arrows").toList().size() == 1);
            // After the turns, that edge is a petal: white up, beside the colour
            // it came with.
            const Cube after = turned(turned(solved, scene.value("notation").toString()),
                                      QString::fromLatin1(c.turns));
            bool petal = false;
            for (const auto& [index, side] : {std::pair{1, Face::B}, std::pair{3, Face::L},
                                              std::pair{5, Face::R}, std::pair{7, Face::F}}) {
                petal = petal ||
                        (after.at(Face::U, index) == Color::White && after.at(side, 1) == other);
            }
            CHECK(petal);
        }
    }

    SECTION("a petal above its colour, and the two turns that take it down") {
        for (const char* drawing : {"lineUp", "turnTwice"}) {
            INFO(drawing);
            const Cube cube = turned(solved, scene_of(drawing).value("notation").toString());
            CHECK(cube.at(Face::U, 7) == Color::White);
            CHECK(cube.at(Face::F, 1) == cube.at(Face::F, 4));
            CHECK(turned(cube, "F2") == solved);
        }
    }

    SECTION("the white cross from underneath: its sides matching, and one turn out") {
        for (const char* drawing : {"crossUnder", "crossWrong"}) {
            INFO(drawing);
            const QVariantMap scene = scene_of(drawing);
            const Cube cube = turned(solved, scene.value("notation").toString());
            const bool right = QString::fromLatin1(drawing) == "crossUnder";
            // The cross is there either way...
            for (const int index : {1, 3, 5, 7}) {
                CHECK(cube.at(Face::D, index) == Color::White);
            }
            // ...and the frames are round pairs that match, or that do not.
            const QVariantList frames = scene.value("frames").toList();
            REQUIRE(frames.size() == 2);
            for (const Face side : {Face::F, Face::R}) {
                CHECK((cube.at(side, 7) == cube.at(side, 4)) == right);
            }
        }
    }

    SECTION("the three kinds of piece: one colour, two and three") {
        const QVariantList parts = scene_of("pieces").value("parts").toList();
        REQUIRE(parts.size() == 3);
        const std::array alone = {"pieceCentre", "pieceEdge", "pieceCorner"};
        for (int i = 0; i < 3; ++i) {
            const auto stickers = stickers_of(parts[i].toMap());
            CHECK(std::ranges::count_if(stickers, &Sticker::lifted) == i + 1);
            const auto one = stickers_of(scene_of(alone.at(static_cast<std::size_t>(i))));
            CHECK(std::ranges::count_if(one, &Sticker::lifted) == i + 1);
        }
        // On a 2x2 the corner is a 2x2's.
        const auto two = stickers_of(scene_of("pieceCorner", 2));
        CHECK(std::ranges::count_if(two, &Sticker::lifted) == 3);
        CHECK(two.size() == 27);
    }
}

TEST_CASE("each strip shows its pattern's turns, every arrow going the way the words say",
          "[qml][learn][art]") {
    // docs/design/teaching/lessons.md, "The six patterns" and "How we say a turn".
    struct Strip {
        const char* drawing;
        const char* notation;
        QStringList words;
    };
    const std::array strips = {
        Strip{"lift", "R U R' U'", {"right up", "top left", "right down", "top right"}},
        Strip{"slideRight",
              "U R U' R' U' F' U F",
              {"top left", "right up", "top right", "right down", "top right",
               "front anticlockwise", "top left", "front clockwise"}},
        Strip{"slideLeft",
              "U' L' U L U F U' F'",
              {"top right", "left up", "top left", "left down", "top left", "front clockwise",
               "top right", "front anticlockwise"}},
        Strip{"door",
              "F R U R' U' F'",
              {"front clockwise", "right up", "top left", "right down", "top right",
               "front anticlockwise"}},
        Strip{"fish",
              "R U R' U R U2 R' U",
              {"right up", "top left", "right down", "top left", "right up", "top left twice",
               "right down", "top left"}},
        Strip{"chase",
              "U R U' L' U R' U' L",
              {"top left", "right up", "top right", "left up", "top left", "right down",
               "top right", "left down"}},
        Strip{"twist", "R' D' R D", {"right down", "bottom left", "right up", "bottom right"}},
    };

    for (const Strip& strip : strips) {
        for (const int size : {3, 2}) {
            INFO(strip.drawing << " on a " << size << "x" << size);
            const QVariantList turns = scene_of(strip.drawing, size).value("turns").toList();
            const QStringList moves = QString::fromLatin1(strip.notation).split(' ');
            REQUIRE(turns.size() == moves.size());
            REQUIRE(turns.size() == strip.words.size());

            for (int i = 0; i < turns.size(); ++i) {
                const QVariantMap turn = turns[i].toMap();
                const QString layer = turn.value("layer").toString();
                const QString direction = turn.value("direction").toString();
                const bool twice = turn.value("twice").toBool();
                INFO("turn " << i + 1 << ", " << moves[i].toStdString());
                CHECK(turn.value("move").toString() == moves[i]);

                QString words = layer + ' ';
                if (direction == "cw") {
                    words += "clockwise";
                } else if (direction == "ccw") {
                    words += "anticlockwise";
                } else {
                    words += direction;
                }
                if (twice) {
                    words += " twice";
                }
                CHECK(words == strip.words[i]);

                // The arrow as it is drawn, on the front of the cube.
                const QVariantList arrows = turn.value("arrows").toList();
                REQUIRE(arrows.size() == 1);
                const QVariantMap arrow = arrows[0].toMap();
                CHECK(arrow.value("heads").toString() == (twice ? "twice" : "end"));
                const QVariantList points = arrow.value("points").toList();
                REQUIRE(points.size() >= 2);
                const auto at = [&points](qsizetype n, int axis) {
                    return points[n].toList()[axis].toDouble();
                };
                const qsizetype last = points.size() - 1;
                CHECK(at(0, 2) > size / 2.0);
                const double dx = at(last, 0) - at(0, 0);
                const double dy = at(last, 1) - at(0, 1);
                if (direction == "left" || direction == "right") {
                    CHECK((direction == "right" ? dx > 1.0 : dx < -1.0));
                    CHECK((layer == "top" ? at(0, 1) > 0 : at(0, 1) < 0));
                    CHECK(dy == 0.0);
                } else if (direction == "up" || direction == "down") {
                    CHECK((direction == "up" ? dy > 1.0 : dy < -1.0));
                    CHECK((layer == "right" ? at(0, 0) > 0 : at(0, 0) < 0));
                    CHECK(dx == 0.0);
                } else {
                    // Twice the area the arc sweeps about the middle of the face:
                    // with y upwards, clockwise is negative.
                    double swept = 0;
                    for (qsizetype n = 0; n < last; ++n) {
                        swept += (at(n, 0) * at(n + 1, 1)) - (at(n + 1, 0) * at(n, 1));
                    }
                    CHECK((direction == "cw" ? swept < -1.0 : swept > 1.0));
                }

                // What is picked out is the layer that turns.
                const auto move = cube::solver::parse_move(moves[i].toStdString());
                REQUIRE(move.has_value());
                for (const Sticker& s : stickers_of(turn)) {
                    const bool centre = std::ranges::count(s.pos, 0) == 2;
                    const bool in_layer = (move->face == Face::U && s.pos[1] == 1) ||
                                          (move->face == Face::D && s.pos[1] == -1) ||
                                          (move->face == Face::R && s.pos[0] == 1) ||
                                          (move->face == Face::L && s.pos[0] == -1) ||
                                          (move->face == Face::F && s.pos[2] == 1);
                    CHECK((s.look == "moving") == (in_layer && !centre));
                }

                // And the solver's own cube agrees about the way: where the front
                // of the layer ends up (or, turning the front, what was on top).
                if (!twice) {
                    const Cube after = Cube::solved().apply(*move);
                    const auto gone_to = [&after](Face face, Color colour) {
                        for (int n = 0; n < 9; ++n) {
                            if (after.at(face, n) == colour) {
                                return true;
                            }
                        }
                        return false;
                    };
                    if (direction == "left") {
                        CHECK(gone_to(Face::L, Color::Green));
                    } else if (direction == "right") {
                        CHECK(gone_to(Face::R, Color::Green));
                    } else if (direction == "up") {
                        CHECK(gone_to(Face::U, Color::Green));
                    } else if (direction == "down") {
                        CHECK(gone_to(Face::D, Color::Green));
                    } else if (direction == "cw") {
                        CHECK(gone_to(Face::R, Color::Yellow));
                    } else {
                        CHECK(gone_to(Face::L, Color::Yellow));
                    }
                }
            }
        }
    }
}

TEST_CASE("a strip reads left to right and then down, and is never mirrored", "[qml][learn][art]") {
    const auto art = lesson_art("fish");
    CHECK_FALSE(
        QQmlProperty::read(art.get(), "LayoutMirroring.enabled", qmlContext(art.get())).toBool());
    CHECK(QQmlProperty::read(art.get(), "LayoutMirroring.childrenInherit", qmlContext(art.get()))
              .toBool());

    // The turns, found among the items on screen: a Loader and a Repeater made
    // them, so they are no QObject children of the drawing.
    std::vector<QQuickItem*> cells;
    std::vector<QQuickItem*> look{art.get()};
    while (!look.empty()) {
        QQuickItem* item = look.back();
        look.pop_back();
        if (item->objectName() == QLatin1String("art.turn")) {
            cells.push_back(item);
        }
        const auto children = item->childItems();
        look.insert(look.end(), children.begin(), children.end());
    }
    REQUIRE(cells.size() == 8);
    std::ranges::sort(cells, {},
                      [](const QQuickItem* cell) { return cell->property("index").toInt(); });
    for (std::size_t i = 1; i < cells.size(); ++i) {
        const bool same_row = cells[i]->y() == cells[i - 1]->y();
        CHECK((same_row ? cells[i]->x() > cells[i - 1]->x() : cells[i]->y() > cells[i - 1]->y()));
    }
}

// A drawing is not mirrored; the place it takes is. In a screen that reads right to left a drawing
// set at the leading edge is at the right, with the words anchored beside it on its other side
// (its box was once anchored at the left in every language, which left those words a width of
// less than nothing), and what is drawn in it still reads from the left.
TEST_CASE(
    "a drawing in a mirrored screen sits at the screen's leading edge and is not itself mirrored",
    "[qml][learn][art]") {
    const auto screen = create(QStringLiteral(
        "import QtQuick\nimport Cubeulator\n"
        "Item { width: 600; height: 200\n"
        "  LayoutMirroring.enabled: true\n"
        "  LayoutMirroring.childrenInherit: true\n"
        "  LessonArt { id: art; objectName: 'art'; drawing: 'fish'; width: 320; height: 200\n"
        "    anchors.left: parent.left }\n"
        "  Item { id: words; objectName: 'words'; height: 10\n"
        "    anchors.left: art.right; anchors.right: parent.right } }"));
    const auto find = [&](const char* name) {
        auto* item = screen->findChild<QQuickItem*>(QString::fromLatin1(name));
        REQUIRE(item != nullptr);
        return item;
    };
    QQuickItem* art = find("art");
    const QQuickItem* words = find("words");
    // The drawing is at the right, and the words take the room to its left.
    CHECK(art->x() == 280.0);
    CHECK(words->x() == 0.0);
    CHECK(words->width() == 280.0);

    // What is drawn in it is not mirrored: the strip's turns go on from the left.
    std::vector<QQuickItem*> cells;
    std::vector<QQuickItem*> look{art};
    while (!look.empty()) {
        QQuickItem* item = look.back();
        look.pop_back();
        if (item->objectName() == QLatin1String("art.turn")) {
            cells.push_back(item);
        }
        const auto children = item->childItems();
        look.insert(look.end(), children.begin(), children.end());
    }
    REQUIRE(cells.size() == 8);
    std::ranges::sort(cells, {},
                      [](const QQuickItem* cell) { return cell->property("index").toInt(); });
    for (std::size_t i = 1; i < cells.size(); ++i) {
        const bool same_row = cells[i]->y() == cells[i - 1]->y();
        CHECK((same_row ? cells[i]->x() > cells[i - 1]->x() : cells[i]->y() > cells[i - 1]->y()));
    }
}

TEST_CASE("every drawing and picture paints, with nothing to say to the log", "[qml][learn][art]") {
    render_in_software();
    const Setting still("motion", "reduced");
    for (const char* theme : {"light", "dark"}) {
        const Setting mode("themeMode", theme);
        const Complaints heard;
        const auto paints = [theme](const char* drawing, int size) {
            INFO(drawing << " " << size << " " << theme);
            const auto art = lesson_art(drawing, size);
            CHECK(covered(silhouette(picture_of(*art, kKeyColour), kKeyColour)) > 0.04);
        };
        for (const char* drawing : kDrawings) {
            paints(drawing, 3);
        }
        // And what is drawn differently for a 2x2.
        for (const char* drawing :
             {"cornerAbove", "twistedCorner", "lift", "chase", "courseDone", "pieceCorner"}) {
            paints(drawing, 2);
        }
        for (int i = 0; i < static_cast<int>(kAnimals.size()); ++i) {
            INFO(kAnimals.at(static_cast<std::size_t>(i)) << " " << theme);
            const auto picture = create(QStringLiteral("import QtQuick\nimport Cubeulator\n"
                                                       "LearnerPicture { width: 96; height: 96; "
                                                       "picture: %1 }")
                                            .arg(i));
            CHECK(covered(silhouette(picture_of(*picture, kKeyColour), kKeyColour)) > 0.25);
        }
        INFO(complaints().join('\n').toStdString());
        CHECK(complaints().isEmpty());
    }
}

// Differentiate Without Colour (iOS), as Theme.colourMarks says it: a shape on each
// sticker that is not white (ColourMark.qml puts the same ones on the other
// screens), drawn into the canvas by art_cube.js.
TEST_CASE("a drawing carries a mark on its stickers when the device asks not to rely on colour",
          "[qml][learn][art]") {
    render_in_software();
    const Setting still("motion", "reduced");
    QObject& theme = singleton("Theme");
    struct Restore {
        QObject& theme;
        QVariant before;
        ~Restore() { theme.setProperty("colourMarks", before); }
    };
    const Restore restore{theme, theme.property("colourMarks")};
    for (const char* drawing : {"whiteCross", "crossWrong", "pieces", "courseDone"}) {
        INFO(drawing);
        REQUIRE(theme.setProperty("colourMarks", false));
        const auto art = lesson_art(drawing);
        const QImage plain = picture_of(*art, kKeyColour);
        REQUIRE(theme.setProperty("colourMarks", true));
        const QImage marked = picture_of(*art, kKeyColour);
        REQUIRE(plain.size() == marked.size());
        int changed = 0;
        for (int y = 0; y < plain.height(); ++y) {
            for (int x = 0; x < plain.width(); ++x) {
                changed += plain.pixel(x, y) != marked.pixel(x, y) ? 1 : 0;
            }
        }
        // Several shapes of some hundreds of pixels each.
        CHECK(changed > 300);
        // And put away, the drawing is as it was.
        REQUIRE(theme.setProperty("colourMarks", false));
        CHECK(picture_of(*art, kKeyColour) == plain);
    }
}

TEST_CASE("a name or a number there is no picture for draws nothing", "[qml][learn][art]") {
    render_in_software();
    const auto art = lesson_art("nothingByThisName");
    CHECK(covered(silhouette(picture_of(*art, kKeyColour), kKeyColour)) == 0.0);
    for (const int number : {-1, 12}) {
        const auto picture =
            create(QStringLiteral("import QtQuick\nimport Cubeulator\n"
                                  "LearnerPicture { width: 96; height: 96; picture: %1 }")
                       .arg(number));
        CHECK(covered(silhouette(picture_of(*picture, kKeyColour), kKeyColour)) == 0.0);
    }
}

TEST_CASE("no two of the twelve pictures have the same shape", "[qml][learn][art]") {
    render_in_software();
    std::vector<std::vector<bool>> shapes;
    for (int i = 0; i < static_cast<int>(kAnimals.size()); ++i) {
        const auto picture =
            create(QStringLiteral("import QtQuick\nimport Cubeulator\n"
                                  "LearnerPicture { width: 96; height: 96; picture: %1 }")
                       .arg(i));
        shapes.push_back(silhouette(picture_of(*picture, kKeyColour), kKeyColour));
    }
    for (std::size_t a = 0; a < shapes.size(); ++a) {
        for (std::size_t b = a + 1; b < shapes.size(); ++b) {
            std::size_t either = 0;
            std::size_t one_only = 0;
            for (std::size_t p = 0; p < shapes[a].size(); ++p) {
                either += shapes[a][p] || shapes[b][p] ? 1U : 0U;
                one_only += shapes[a][p] != shapes[b][p] ? 1U : 0U;
            }
            INFO(kAnimals.at(a) << " and " << kAnimals.at(b));
            // At least this much of the two silhouettes is in one and not the other.
            CHECK(static_cast<double>(one_only) / static_cast<double>(either) > 0.12);
        }
    }
}

// --- The contact sheets -----------------------------------------------------
//
// What the drawings are approved from. Not a test, and not run by ctest:
//
//   CUBEULATOR_ART_SHEETS=<folder> QT_QPA_PLATFORM=offscreen
//       cube_qml_tests "contact sheets of the drawings and pictures"
//
// from the build's bin folder. Off screen, so that no monitor limits how big a
// sheet can be; QT_SCALE_FACTOR=2 makes them twice as sharp.
namespace {

constexpr auto kSheet = R"QML(
import QtQuick
import Cubeulator

Rectangle {
    id: sheet
    property var items: []
    property string title: ""
    property int across: 1100
    color: Theme.paper
    width: across + 48
    height: flow.y + flow.height + 24

    Text {
        id: heading
        x: 24; y: 18
        width: sheet.across
        text: sheet.title
        wrapMode: Text.Wrap
        font.family: Theme.fontHeading; font.weight: Font.ExtraBold; font.pixelSize: 22
        color: Theme.ink
    }
    Flow {
        id: flow
        x: 24
        y: heading.y + heading.height + 18
        width: sheet.across
        spacing: 20
        Repeater {
            model: sheet.items
            delegate: Column {
                id: entry
                required property var modelData
                width: modelData.w
                spacing: 8
                Rectangle {
                    width: entry.modelData.w
                    height: entry.modelData.h
                    color: "transparent"
                    border.width: 1
                    border.color: Theme.neutral200
                    Loader {
                        anchors.fill: parent
                        anchors.margins: entry.modelData.pad
                        sourceComponent: entry.modelData.drawing !== undefined ? art : animal
                    }
                    Component {
                        id: art
                        LessonArt {
                            drawing: entry.modelData.drawing
                            cubeSize: entry.modelData.size
                        }
                    }
                    Component {
                        id: animal
                        LearnerPicture { picture: entry.modelData.picture }
                    }
                }
                Text {
                    width: parent.width
                    text: entry.modelData.label
                    horizontalAlignment: Text.AlignHCenter
                    wrapMode: Text.Wrap
                    font.family: Theme.fontHeading
                    font.pixelSize: entry.modelData.w < 100 ? 11 : 14
                    color: Theme.ink
                }
            }
        }
    }
}
)QML";

[[nodiscard]] QVariant drawing_entry(const char* name, const QString& label, int w, int h,
                                     int size = 3) {
    return QVariantMap{{"drawing", name}, {"label", label}, {"w", w},
                       {"h", h},          {"size", size},   {"pad", w < 200 ? 6 : 12}};
}

[[nodiscard]] QVariant animal_entry(int picture, int side) {
    return QVariantMap{{"picture", picture},
                       {"label", QStringLiteral("%1 %2").arg(picture).arg(
                                     kAnimals.at(static_cast<std::size_t>(picture)))},
                       {"w", side},
                       {"h", side},
                       {"pad", side / 12}};
}

struct Named {
    const char* drawing;
    const char* label;
};

constexpr std::array kSituations = {
    Named{"whiteOnRight", "White facing you, on the right"},
    Named{"whiteOnLeft", "White facing you, on the left"},
    Named{"whiteAtTop", "White facing you, at the top"},
    Named{"whiteAtBottom", "White facing you, at the bottom"},
    Named{"whiteUnder", "White underneath"},
    Named{"lineUp", "A petal above its colour"},
    Named{"turnTwice", "Turn that side twice"},
    Named{"crossUnder", "The white cross, sides matching"},
    Named{"crossWrong", "The white cross, sides not matching"},
    Named{"pieceCentre", "A centre"},
    Named{"pieceEdge", "An edge"},
    Named{"pieceCorner", "A corner"},
    Named{"daisy", "The daisy"},
    Named{"whiteCross", "The white cross (seen from underneath, sides folded out)"},
    Named{"cornerAbove", "A corner above its space"},
    Named{"tGoesLeft", "The upside-down T: goes left"},
    Named{"tGoesRight", "The upside-down T: goes right"},
    Named{"yellowDot", "Yellow: a dot"},
    Named{"yellowL", "Yellow: an L, to the back and left"},
    Named{"yellowLine", "Yellow: a line, left to right"},
    Named{"yellowPlus", "Yellow: a plus"},
    Named{"matchingPair", "A matching pair at the back and right (from above)"},
    Named{"twistedCorner", "A corner that is home but twisted"},
    Named{"lessonDone", "Lesson done"},
    Named{"courseDone", "Course done"},
};

constexpr std::array kPatterns = {
    Named{"lift", "The Lift: right up, top left, right down, top right (R U R' U')"},
    Named{"slideRight",
          "The Slide, to the right: top left, right up, top right, right down, top right, front "
          "anticlockwise, top left, front clockwise (U R U' R' U' F' U F)"},
    Named{"slideLeft",
          "The Slide, to the left: top right, left up, top left, left down, top left, front "
          "clockwise, top right, front anticlockwise (U' L' U L U F U' F')"},
    Named{"door",
          "The Door: front clockwise, right up, top left, right down, top right, front "
          "anticlockwise (F R U R' U' F')"},
    Named{"fish",
          "The Fish: right up, top left, right down, top left, right up, top left twice, right "
          "down, top left (R U R' U R U2 R' U)"},
    Named{"chase",
          "The Chase: top left, right up, top right, left up, top left, right down, top right, "
          "left down (U R U' L' U R' U' L)"},
    Named{"twist", "The Twist: right down, bottom left, right up, bottom right (R' D' R D)"},
};

void save_sheet(const QDir& folder, const QString& name, const QString& title,
                const QVariantList& items, int across) {
    const auto sheet = create(QString::fromLatin1(kSheet));
    REQUIRE(sheet->setProperty("title", title));
    REQUIRE(sheet->setProperty("across", across));
    REQUIRE(sheet->setProperty("items", items));
    wait_a_moment(100);
    const QImage image = picture_of(*sheet, singleton("Theme").property("paper").value<QColor>());
    REQUIRE(image.save(folder.filePath(name)));
}

}  // namespace

TEST_CASE("contact sheets of the drawings and pictures", "[.art-sheets]") {
    const QString where = qEnvironmentVariable("CUBEULATOR_ART_SHEETS");
    if (where.isEmpty()) {
        SKIP("set CUBEULATOR_ART_SHEETS to the folder the sheets should go in");
    }
    render_in_software();
    REQUIRE(QDir().mkpath(where));
    const QDir folder(where);
    const Setting still("motion", "reduced");

    for (const char* theme : {"light", "dark"}) {
        const Setting mode("themeMode", theme);
        const QString suffix = QStringLiteral("-%1.png").arg(theme);

        QVariantList lessons{
            drawing_entry("pieces", "The three kinds of piece: centre, edge, corner", 460, 240)};
        for (const Named& named : kSituations) {
            lessons << drawing_entry(named.drawing, named.label, 220, 220);
        }
        save_sheet(folder, "1-lesson-drawings" + suffix,
                   "Lesson drawings, at iPad size. The cube is held yellow up, green front.",
                   lessons, 940);

        QVariantList strips;
        for (const Named& named : kPatterns) {
            strips << drawing_entry(named.drawing, named.label, 460, 240);
        }
        save_sheet(folder, "2-patterns" + suffix,
                   "The patterns, one cube for each turn, read left to right and then down.",
                   strips, 940);

        QVariantList animals;
        for (int i = 0; i < static_cast<int>(kAnimals.size()); ++i) {
            animals << animal_entry(i, 210);
        }
        save_sheet(folder, "3-learner-pictures" + suffix, "The twelve learner pictures.", animals,
                   900);

        QVariantList phone;
        for (int i = 0; i < static_cast<int>(kAnimals.size()); ++i) {
            phone << animal_entry(i, 64);
        }
        for (const Named& named : kPatterns) {
            phone << drawing_entry(named.drawing, QString::fromLatin1(named.drawing), 343, 172);
        }
        phone << drawing_entry("pieces", "pieces", 343, 172);
        for (const Named& named : kSituations) {
            phone << drawing_entry(named.drawing, QString::fromLatin1(named.drawing), 104, 104);
        }
        save_sheet(folder, "4-phone-size" + suffix, "At phone size (a 375 point screen).", phone,
                   732);

        QVariantList small;
        for (const Named& named : {Named{"cornerAbove", "A corner above its space"},
                                   Named{"twistedCorner", "A corner home but twisted"},
                                   Named{"courseDone", "2x2 course done"}}) {
            small << drawing_entry(named.drawing, named.label, 220, 220, 2);
        }
        for (const Named& named : kPatterns) {
            const QString drawing = QString::fromLatin1(named.drawing);
            if (drawing == "lift" || drawing == "chase" || drawing == "twist") {
                small << drawing_entry(named.drawing, named.label, 460, 240, 2);
            }
        }
        save_sheet(folder, "5-two-by-two" + suffix, "What the 2x2 lessons show.", small, 940);
    }

    // The shapes alone, as a child who could not tell the colours would see them.
    const Setting mode("themeMode", "light");
    QImage shapes(4 * 220, 3 * 250, QImage::Format_RGB32);
    shapes.fill(QColor("#F3F2F2"));
    QPainter painter(&shapes);
    painter.setPen(QColor("#201E1D"));
    for (int i = 0; i < static_cast<int>(kAnimals.size()); ++i) {
        const auto picture =
            create(QStringLiteral("import QtQuick\nimport Cubeulator\n"
                                  "LearnerPicture { width: 190; height: 190; picture: %1 }")
                       .arg(i));
        QImage shape = picture_of(*picture, kKeyColour).scaled(190, 190);
        for (int y = 0; y < shape.height(); ++y) {
            for (int x = 0; x < shape.width(); ++x) {
                const QColor c = shape.pixelColor(x, y);
                const bool page = c.red() > 200 && c.blue() > 200 && c.green() < 60;
                shape.setPixelColor(x, y, page ? QColor("#F3F2F2") : QColor("#201E1D"));
            }
        }
        const QRect cell((i % 4) * 220 + 15, (i / 4) * 250 + 15, 190, 190);
        painter.drawImage(cell, shape);
        painter.drawText(
            cell.translated(0, 205).adjusted(0, 0, 0, -165), Qt::AlignHCenter,
            QStringLiteral("%1 %2").arg(i).arg(kAnimals.at(static_cast<std::size_t>(i))));
    }
    painter.end();
    REQUIRE(shapes.save(folder.filePath("6-picture-shapes-only.png")));
}
