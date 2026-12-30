// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
// The converted screens, switched live between languages.
//
// What the plan asks of E2b, on the screens it converted:
//   * the language changes under a screen that is already up, with no
//     restart, and every string follows;
//   * the pseudo-locale (longer, accented, bracketed) truncates nothing;
//   * right to left mirrors the layout - and the cube, and the direction of
//     any turn, do not move.
//
// The whole app, driven through its windows, is the system tests' job
// (tests/system, E0a); this is the part that needs no window and so runs
// anywhere the solve lane's cube tests run.
#include "cube_view_reading.hpp"
#include "screen_app.hpp"

#include "learn/cards/learner_store.hpp"
#include "learn/path/learn_controller.hpp"

#include <catch2/catch_test_macros.hpp>
#include <catch2/generators/catch_generators.hpp>

#include <cube/nxn/cube.hpp>
#include <cube/nxn/strategy.hpp>
#include <cube/solver/cube.hpp>
#include <cube/solver/notation.hpp>
#include <cube/solver/solver.hpp>

#include <QColor>
#include <QDir>
#include <QFont>
#include <QFontDatabase>
#include <QGuiApplication>
#include <QImage>
#include <QMetaObject>
#include <QQmlComponent>
#include <QQuickItem>
#include <QQuickWindow>
#include <QStringList>
#include <QSurfaceFormat>
#include <QTemporaryDir>
#include <QUrl>
#include <QVariant>

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <functional>
#include <initializer_list>
#include <map>
#include <memory>
#include <optional>
#include <string_view>
#include <vector>

using cube::solver::Color;
using cube::solver::Cube;
using cube::solver::Face;
using cube::solver::Move;
using cube::test::all_moves;
using cube::test::letter;
using cube::test::wait_for;

namespace {

namespace t = cube::i18n_test;

[[nodiscard]] std::string str(const QString& s) {
    return s.toStdString();
}

// A screen of the app as an item, laid out at a window's size, inside the
// same root the app puts it in: mirrored when the language is written right
// to left (Main.qml's Loader sets exactly this).
class Screen {
public:
    Screen(const QString& type, int width, int height) {
        QQmlComponent root_component(&t::engine());
        root_component.setData(R"QML(
            import QtQuick
            import Cubeulator
            Item {
                LayoutMirroring.enabled: LanguageManager.rtl
                LayoutMirroring.childrenInherit: true
            }
        )QML",
                               QUrl(QStringLiteral("qrc:/i18n_test_root.qml")));
        REQUIRE_FALSE(root_component.isError());
        root_.reset(qobject_cast<QQuickItem*>(root_component.create()));
        REQUIRE(root_ != nullptr);
        root_->setWidth(width);
        root_->setHeight(height);

        QQmlComponent component(&t::engine());
        component.loadFromModule("Cubeulator", type);
        INFO(str(component.errorString()));
        REQUIRE_FALSE(component.isError());
        screen_.reset(qobject_cast<QQuickItem*>(component.create()));
        REQUIRE(screen_ != nullptr);
        screen_->setParentItem(root_.get());
        screen_->setWidth(width);
        screen_->setHeight(height);
        settle();
    }

    [[nodiscard]] QQuickItem* item() const { return screen_.get(); }
    [[nodiscard]] QQuickItem* root() const { return root_.get(); }

    // Puts the screen in `window`, so that it can be drawn.
    void show_in(QQuickWindow& window) {
        window.resize(static_cast<int>(root_->width()), static_cast<int>(root_->height()));
        root_->setParentItem(window.contentItem());
        settle();
    }

    // Positioners lay their children out, and lists make the rows they show,
    // when a window polishes them; there is no window, so ask each, outermost
    // first. One pass settles one level of positioner inside positioner (a column
    // of rows of columns, as a lesson's words have), so there are enough of them.
    void settle() {
        QCoreApplication::processEvents();
        for (int pass = 0; pass < 8; ++pass) {
            lay_out(screen_.get());
            QCoreApplication::processEvents();
        }
    }

    // Every visible item of `class_name`.
    [[nodiscard]] QList<QQuickItem*> find_all(const char* class_name) const {
        QList<QQuickItem*> found;
        visit(screen_.get(), [&](QQuickItem* item) {
            if (item->isVisible() && item->inherits(class_name)) {
                found.append(item);
            }
        });
        return found;
    }

    // The text of every visible Text on the screen.
    [[nodiscard]] QStringList texts() const {
        QStringList out;
        for (QQuickItem* text : find_all("QQuickText")) {
            const QString value = text->property("text").toString();
            if (!value.isEmpty()) {
                out.append(value);
            }
        }
        return out;
    }

    // The first visible item whose class name starts with `prefix` and which
    // has a `text` property equal to `text`.
    [[nodiscard]] QQuickItem* button(const QString& text) const {
        QQuickItem* found = nullptr;
        visit(screen_.get(), [&](QQuickItem* item) {
            if (found == nullptr && item->isVisible() &&
                QString::fromLatin1(item->metaObject()->className())
                    .startsWith(QLatin1String("AppButton")) &&
                item->property("text").toString() == text) {
                found = item;
            }
        });
        return found;
    }

    // The first visible item called `name` (its objectName), or null.
    [[nodiscard]] QQuickItem* item_named(const QString& name) const {
        QQuickItem* found = nullptr;
        visit(screen_.get(), [&](QQuickItem* item) {
            if (found == nullptr && item->isVisible() && item->objectName() == name) {
                found = item;
            }
        });
        return found;
    }

    // Where `item` sits in the screen's own coordinates: the left edge.
    [[nodiscard]] double left_of(const QQuickItem* item) const {
        return item->mapToItem(screen_.get(), QPointF(0, 0)).x();
    }

    // The buttons pushed below the bottom of the screen, which cannot be
    // pressed. Inside a scrolling area below the fold is where they belong.
    [[nodiscard]] QStringList buttons_below_screen() const {
        QStringList bad;
        visit(screen_.get(), [&](QQuickItem* item) {
            if (!item->isVisible() || !QString::fromLatin1(item->metaObject()->className())
                                           .startsWith(QLatin1String("AppButton"))) {
                return;
            }
            for (const QQuickItem* up = item->parentItem(); up != nullptr; up = up->parentItem()) {
                if (up->inherits("QQuickFlickable")) {
                    return;
                }
            }
            const QPointF bottom = item->mapToItem(screen_.get(), QPointF(0, item->height()));
            if (bottom.y() > screen_->height() + 0.5) {
                bad.append(item->property("text").toString());
            }
        });
        return bad;
    }

    // The labels that do not fit inside the button they are in.
    [[nodiscard]] QStringList labels_outside_buttons() const {
        QStringList bad;
        visit(screen_.get(), [&](QQuickItem* item) {
            if (!item->isVisible() || !QString::fromLatin1(item->metaObject()->className())
                                           .startsWith(QLatin1String("AppButton"))) {
                return;
            }
            const QRectF box =
                item->mapRectToItem(screen_.get(), QRectF(0, 0, item->width(), item->height()));
            visit(item, [&](QQuickItem* inner) {
                if (inner == item || !inner->isVisible() || !inner->inherits("QQuickText")) {
                    return;
                }
                const QString shown = inner->property("text").toString();
                if (shown.isEmpty()) {
                    return;
                }
                const double w = inner->property("contentWidth").toDouble();
                const QPointF at = inner->mapToItem(screen_.get(), QPointF(0, 0));
                if (at.x() < box.left() - 0.5 || at.x() + w > box.right() + 0.5) {
                    bad.append(shown);
                }
            });
        });
        return bad;
    }

    // The item of `name` (its objectName) below the screen.
    [[nodiscard]] QQuickItem* find(const char* name) const {
        return screen_->findChild<QQuickItem*>(QString::fromLatin1(name));
    }

    // The strings and buttons (and the items named in `boxes`, by objectName: the cube) that
    // lie on top of each other, as drawn. A panel shorter than what it holds draws one thing
    // over the next while every string in it still fits its own box, which no check of a
    // single string can see. A string is measured by the text it holds and where its
    // alignment puts it, not by the box it was given; a button and a named item by their
    // boxes. A string in a button is the button's own (the button stands for it), and what a
    // clipping parent cuts off (the part of a scrolled list that is out of view) is not
    // drawn, so it is not counted.
    [[nodiscard]] QStringList drawn_over_each_other(
        std::initializer_list<const char*> boxes = {}) const {
        struct Drawn {
            const QQuickItem* item;
            QRectF rect;
            QString name;
        };
        std::vector<Drawn> drawn;
        visit(screen_.get(), [&](QQuickItem* item) {
            const bool is_text = item->inherits("QQuickText");
            const bool is_button = QString::fromLatin1(item->metaObject()->className())
                                       .startsWith(QLatin1String("AppButton"));
            const bool is_named = std::any_of(boxes.begin(), boxes.end(), [&](const char* name) {
                return item->objectName() == QLatin1String(name);
            });
            if (!item->isVisible() || !(is_text || is_button || is_named)) {
                return;
            }
            double opacity = 1;
            for (const QQuickItem* up = item; up != nullptr; up = up->parentItem()) {
                opacity *= up->opacity();
                // A button's label is the button's own: the button stands for it.
                if (is_text && up != item &&
                    QString::fromLatin1(up->metaObject()->className())
                        .startsWith(QLatin1String("AppButton"))) {
                    return;
                }
            }
            if (opacity < 0.01) {
                return;
            }
            QRectF box(0, 0, item->width(), item->height());
            QString name = QStringLiteral("item ") + item->objectName();
            if (is_button) {
                name = QStringLiteral("button \"") + item->property("text").toString() +
                       QStringLiteral("\"");
            } else if (is_text) {
                const QString shown = item->property("text").toString();
                if (shown.isEmpty()) {
                    return;
                }
                name = QStringLiteral("text \"") + shown.left(40) + QStringLiteral("\"");
                const double w = item->property("contentWidth").toDouble();
                const double h = item->property("contentHeight").toDouble();
                const double left = item->property("leftPadding").toDouble();
                const double top = item->property("topPadding").toDouble();
                const double room_w =
                    item->width() - left - item->property("rightPadding").toDouble();
                const double room_h =
                    item->height() - top - item->property("bottomPadding").toDouble();
                // QQuickText::HAlignment and VAlignment are Qt::Alignment's values.
                const int across = item->property("effectiveHorizontalAlignment").toInt();
                const int down = item->property("verticalAlignment").toInt();
                const double x = left + (across == Qt::AlignRight     ? room_w - w
                                         : across == Qt::AlignHCenter ? (room_w - w) / 2
                                                                      : 0);
                const double y = top + (down == Qt::AlignBottom    ? room_h - h
                                        : down == Qt::AlignVCenter ? (room_h - h) / 2
                                                                   : 0);
                box = QRectF(x, y, w, h);
            }
            QRectF shown_at = item->mapRectToItem(screen_.get(), box);
            for (const QQuickItem* up = item->parentItem(); up != nullptr; up = up->parentItem()) {
                if (up->clip()) {
                    shown_at &=
                        up->mapRectToItem(screen_.get(), QRectF(0, 0, up->width(), up->height()));
                }
            }
            if (!shown_at.isEmpty()) {
                drawn.push_back({item, shown_at, name});
            }
        });
        // Whether `inner` is `outer` or something in it (a named box with strings in it).
        const auto inside = [](const QQuickItem* inner, const QQuickItem* outer) {
            for (const QQuickItem* up = inner; up != nullptr; up = up->parentItem()) {
                if (up == outer) {
                    return true;
                }
            }
            return false;
        };
        QStringList bad;
        for (std::size_t a = 0; a < drawn.size(); ++a) {
            for (std::size_t b = a + 1; b < drawn.size(); ++b) {
                if (inside(drawn[a].item, drawn[b].item) || inside(drawn[b].item, drawn[a].item)) {
                    continue;
                }
                const QRectF both = drawn[a].rect.intersected(drawn[b].rect);
                if (both.width() > 0.5 && both.height() > 0.5) {
                    bad.append(QStringLiteral("%1 over %2 (%3 x %4)")
                                   .arg(drawn[a].name, drawn[b].name)
                                   .arg(both.width(), 0, 'f', 1)
                                   .arg(both.height(), 0, 'f', 1));
                }
            }
        }
        return bad;
    }

    // Whether LayoutMirroring is in force where `parent` is: a probe made as
    // a child sees the inherited state.
    [[nodiscard]] bool mirrored_under(QQuickItem* parent) const {
        QQmlComponent probe(&t::engine());
        probe.setData("import QtQuick\nItem { property bool mirrored: LayoutMirroring.enabled }",
                      QUrl(QStringLiteral("qrc:/i18n_test_probe.qml")));
        REQUIRE_FALSE(probe.isError());
        std::unique_ptr<QQuickItem> item(qobject_cast<QQuickItem*>(probe.create()));
        REQUIRE(item != nullptr);
        item->setParentItem(parent);
        return item->property("mirrored").toBool();
    }

private:
    static void visit(QQuickItem* item, const std::function<void(QQuickItem*)>& fn) {
        fn(item);
        for (QQuickItem* child : item->childItems()) {
            visit(child, fn);
        }
    }
    static void lay_out(QQuickItem* item) {
        if (item->inherits("QQuickBasePositioner") || item->inherits("QQuickItemView")) {
            QMetaObject::invokeMethod(item, "forceLayout");
        }
        for (QQuickItem* child : item->childItems()) {
            lay_out(child);
        }
    }

    std::unique_ptr<QQuickItem> root_;
    std::unique_ptr<QQuickItem> screen_;
};

// English first, whatever the last test left behind.
void in_language(const char* code) {
    REQUIRE(t::language().preview(QString::fromLatin1(code)));
    QCoreApplication::processEvents();
}

}  // namespace

// The permission screen words itself by whether the camera was refused, which
// is the machine's state, not the test's: ask the screen which it is showing.
// The words are ids, read in whatever language is installed when asked.
struct PermissionWords {
    const char* title_id;
    const char* act_id;
    explicit PermissionWords(const Screen& screen) {
        const bool denied = screen.item()->property("denied").toBool();
        title_id = denied ? "permission.refused.title" : "permission.title";
        act_id = denied ? "common.tryAgain" : "permission.allow";
    }
    [[nodiscard]] QString title() const { return qtTrId(title_id); }
    [[nodiscard]] QString act() const { return qtTrId(act_id); }
};

TEST_CASE("a screen that is up changes language without being made again",
          "[i18n][screen][switch]") {
    in_language("en");
    Screen screen("PermissionScreen", 900, 640);
    const PermissionWords words(screen);
    const QString english_title = words.title();
    REQUIRE(screen.texts().contains(english_title));
    REQUIRE(screen.button(words.act()) != nullptr);

    // The pseudo-locale: every string is the bracketed, accented one.
    in_language("xx");
    const QStringList pseudo = screen.texts();
    REQUIRE_FALSE(pseudo.isEmpty());
    for (const QString& text : pseudo) {
        INFO("shown in the pseudo-locale: " << str(text));
        // Product name and nothing else may lack the brackets: an unbracketed
        // string is one that never went through an id lookup.
        CHECK(text.startsWith(QLatin1Char('[')));
        CHECK(text.endsWith(QLatin1Char(']')));
    }
    CHECK_FALSE(screen.texts().contains(english_title));

    // German is a draft: its own words show, and the direction stays what it
    // was.
    in_language("de");
    CHECK_FALSE(t::language().rtl());
    CHECK_FALSE(screen.texts().contains(english_title));
    CHECK(screen.texts().contains(words.title()));

    // Hebrew is a draft: its own words show, and the direction flips.
    in_language("he");
    CHECK(t::language().rtl());
    CHECK(QGuiApplication::layoutDirection() == Qt::RightToLeft);
    CHECK_FALSE(screen.texts().contains(english_title));
    CHECK(screen.texts().contains(words.title()));
    CHECK(screen.mirrored_under(screen.item()));

    // And back: the same screen, the same item, English and left to right.
    in_language("en");
    CHECK_FALSE(t::language().rtl());
    CHECK(QGuiApplication::layoutDirection() == Qt::LeftToRight);
    CHECK(screen.texts().contains(english_title));
    CHECK_FALSE(screen.mirrored_under(screen.item()));
}

namespace {

// A solution in the controller, for the screen that lists one: its rows are
// the longest strings it has. Made once; the controller keeps it.
void have_a_solution() {
    SolveController& solve = t::controllers().solve;
    // Or one left by the 5x5 below, that a later language starts from.
    if (solve.totalMoves() == 0 || solve.size() != 3) {
        solve.solveCube(cube::solver::random_scramble(21));
    }
    REQUIRE(wait_for([&]() { return !solve.isSolving(); }, 60'000));
    REQUIRE(solve.totalMoves() > 0);
}

// A solution to a 5x5, for the words only a cube bigger than a 3x3 has: the
// layers in a turn, the skip to the 3x3 and the label above the methods. Made
// afresh each time: it replaces whatever the controller held.
void have_a_big_solution() {
    SolveController& solve = t::controllers().solve;
    const QVariantMap started =
        solve.solveScramble(5, QStringLiteral("R U R' U' F2 2R Rw 2U' 3Rw2 B L2 D' 2F'"));
    REQUIRE(started.value(QStringLiteral("ok")).toBool());
    REQUIRE(wait_for([&]() { return !solve.isSolving(); }, 60'000));
    REQUIRE(solve.size() == 5);
    REQUIRE(solve.totalMoves() > 0);
}

// The same, stepped on to a turn of several layers together: the move in words
// then names a range of layers ("Right · layers 1 to 3 · quarter turn"),
// the longest it gets.
void have_a_wide_solution() {
    have_a_big_solution();
    SolveController& solve = t::controllers().solve;
    for (int step = 0;
         step < solve.totalMoves() && solve.currentMoveFirst() == solve.currentMoveLast(); ++step) {
        solve.nextMove();
    }
    INFO("move " << solve.moveIndex() << " of " << solve.totalMoves());
    REQUIRE(solve.currentMoveFirst() != solve.currentMoveLast());
    // Stepping is a solve begun, which the history keeps; the history screen
    // is held empty here and with rows by have_a_history, each on its own.
    t::controllers().history.clear();
}

// A history with two rows in it, for the screen that lists them: a 5x5 that was
// finished, with the time it took, and above it - newest first - another left
// part-way, whose "turn 12 of ..." is the longest summary a row has. Replaces
// whatever was kept; cleared again by whoever is done with it.
void have_a_history() {
    SolveController& solve = t::controllers().solve;
    auto& history = t::controllers().history;
    history.clear();

    have_a_big_solution();
    solve.nextMove();
    REQUIRE(history.count() == 1);
    // The complete screen's clock: more minutes than a first solve has.
    history.setElapsedSeconds(7384);
    history.finish();

    have_a_big_solution();
    for (int step = 0; step < 12 && solve.moveIndex() < solve.totalMoves(); ++step) {
        solve.nextMove();
    }
    REQUIRE(history.count() == 2);
    INFO("turn " << solve.moveIndex() << " of " << solve.totalMoves());
    REQUIRE(solve.moveIndex() >= 12);
}

// What the camera read of a 3x3, for the screen where it is looked over: the sides
// as the camera had them (it could not tell which way up each was held, which has
// the colours screen say so), and a sticker it was unsure of on the front.
void have_a_scan_to_check() {
    const auto cube = cube::nxn::random_scramble({.size = 3, .seed = 6, .moves = 40});
    cube::app::Reading reading;
    reading.size = 3;
    for (const auto colour : cube.facelets()) {
        reading.stickers.push_back(static_cast<std::int8_t>(colour));
    }
    reading.doubtful.assign(reading.stickers.size(), 0);
    reading.doubtful.at(static_cast<std::size_t>(cube::nxn::Face::F) * 9) = 1;
    reading.upright = false;
    t::controllers().colours.loadReading(reading);
}

// The colours screen with the box for describing a side open, and a description
// the screen has refused: the longest the screen gets.
void describing_wrongly(Screen& screen) {
    screen.item()->setProperty("describing", true);
    screen.settle();
    QQuickItem* field = screen.item_named(QStringLiteral("colours.describeText"));
    REQUIRE(field != nullptr);
    field->setProperty("text", QStringLiteral("GGG/GXG/GGG"));
    QQuickItem* box = screen.item_named(QStringLiteral("colours.describeBox"));
    REQUIRE(box != nullptr);
    REQUIRE(QMetaObject::invokeMethod(box, "apply"));
    screen.settle();
    // The complaint is on the screen, or the screen is not the longest it gets.
    QQuickItem* error = screen.item_named(QStringLiteral("colours.describeError"));
    REQUIRE(error != nullptr);
    REQUIRE(error->isVisible());
}

// The solve screen of a 3x3 the camera read, which has the way to look its colours over
// (the screen asks the scan; the layout checks have none, so say so): one more button
// than the screen otherwise has.
void from_a_scan(Screen& screen) {
    screen.item()->setProperty("fromScan", true);
    screen.settle();
    const QQuickItem* check = screen.item_named(QStringLiteral("solve.checkColours"));
    REQUIRE(check != nullptr);
    REQUIRE(check->isVisible());
}

// The hold screen once the cube was said not to match: what to try, and the three
// ways on, which is the longest it gets.
void not_matching(Screen& screen) {
    REQUIRE(QMetaObject::invokeMethod(screen.item(), "showAdvice"));
    screen.settle();
    const QQuickItem* back = screen.item_named(QStringLiteral("hold.goBack"));
    REQUIRE(back != nullptr);
    REQUIRE(back->isVisible());
}

// Whether `item` stands at an angle on the screen: it, or something it is in
// below the screen, is turned by other than half-turns.
[[nodiscard]] bool is_turned(const QQuickItem* item, const QQuickItem* screen) {
    double angle = 0;
    for (const QQuickItem* up = item; up != nullptr && up != screen; up = up->parentItem()) {
        angle += up->rotation();
    }
    return std::fmod(std::fabs(angle), 180.0) > 0.5;
}

// "Keep a history of solves" switched off for as long as this is in scope.
struct KeepOff {
    KeepOff() { t::controllers().history.setKeep(false); }
    ~KeepOff() { t::controllers().history.setKeep(true); }
    KeepOff(const KeepOff&) = delete;
    KeepOff& operator=(const KeepOff&) = delete;
};

void holds_the_layout_of(const char* language, std::initializer_list<const char*> types,
                         const std::function<void(Screen&)>& prepare = {}) {
    struct Size {
        int w;
        int h;
        const char* what;
    };
    const Size sizes[] = {{900, 640, "wide"},
                          {390, 780, "narrow"},
                          {744, 1133, "iPad mini"},
                          {1032, 1376, "13-inch iPad"},
                          {1376, 1032, "13-inch iPad sideways"}};
    for (const char* type : types) {
        for (const Size& size : sizes) {
            in_language(language);
            Screen screen(type, size.w, size.h);
            if (prepare) {
                prepare(screen);
                screen.settle();
            }
            INFO(language << ", " << type << ", " << size.what);
            int checked = 0;
            for (QQuickItem* text : screen.find_all("QQuickText")) {
                const QString shown = text->property("text").toString();
                if (shown.isEmpty()) {
                    continue;
                }
                INFO("text: " << str(shown));
                ++checked;
                // A string that elides, or is cut at a line count, says so.
                CHECK_FALSE(text->property("truncated").toBool());

                const double content_w = text->property("contentWidth").toDouble();
                const double content_h = text->property("contentHeight").toDouble();
                const bool wraps = text->property("wrapMode").toInt() != 0;
                // The box the string was given holds it: down, for one that
                // wraps; and across for every one, wrapped or not. A wrapped
                // line that is still wider than its box is a word with no
                // place to break, or a box measured by something other than
                // the text it holds.
                if (wraps) {
                    CHECK(content_h <= text->height() + 0.5);
                }
                CHECK(content_w <= text->width() + 0.5);
                // And it stays inside the window: nothing runs off an edge. The
                // box is measured as it is drawn, through every turn on the
                // way up: a name stood a quarter-turned is as tall as it is
                // long, and not as wide.
                const QRectF drawn =
                    text->mapRectToItem(screen.item(), QRectF(0, 0, content_w, content_h));
                CHECK(drawn.left() >= -0.5);
                CHECK(drawn.right() <= screen.item()->width() + 0.5);
                // And inside the pane it was put in: a string longer than its
                // column does not cross into the next one.
                if (const QQuickItem* parent = text->parentItem();
                    parent != nullptr && parent != screen.item() && parent->width() > 0) {
                    const QRectF in_pane =
                        text->mapRectToItem(parent, QRectF(0, 0, content_w, content_h));
                    CHECK(in_pane.right() <= parent->width() + 0.5);
                    // A turned string runs up its pane, not along it: it stays
                    // inside on both axes.
                    if (is_turned(text, screen.item())) {
                        CHECK(in_pane.left() >= -0.5);
                        CHECK(in_pane.top() >= -0.5);
                        CHECK(in_pane.bottom() <= parent->height() + 0.5);
                    }
                }
            }
            // A screen that read no text proves nothing.
            CHECK(checked >= 3);

            // A button's label lies inside the button: one that is longer
            // than a fixed-width button runs out of it.
            for (const QString& overflow : screen.labels_outside_buttons()) {
                FAIL_CHECK("label outside its button: " << str(overflow));
            }
            // And a button the longer text has pushed off the bottom of the
            // window is a button nobody can press.
            for (const QString& pushed : screen.buttons_below_screen()) {
                FAIL_CHECK("button below the window: " << str(pushed));
            }
            // And nothing is drawn on top of anything else: a panel shorter than what
            // it holds sets its last string over the next one's, and a pane placed with an
            // x lies over the one beside it when the layout mirrors.
            for (const QString& over : screen.drawn_over_each_other()) {
                FAIL_CHECK("drawn over each other: " << str(over));
            }
        }
    }
}

// The Licences screen with the notice of one component open: the longest name
// the list has, which is the heading that wraps the most.
void reading_the_longest_name(Screen& screen) {
    const QVariantList entries = screen.item()->property("entries").toList();
    int longest = 1;
    for (int i = 1; i < entries.size(); ++i) {
        if (entries[i].toMap().value("name").toString().size() >
            entries[longest].toMap().value("name").toString().size()) {
            longest = i;
        }
    }
    REQUIRE(QMetaObject::invokeMethod(screen.item(), "open", Q_ARG(QVariant, QVariant(longest))));
}

// The notices missing, for as long as this is in scope: the screen says so.
struct NoticesMissing {
    NoticesMissing() {
        t::controllers().about.setNoticesPath(QStringLiteral("no-such-notices.json"));
    }
    ~NoticesMissing() {
        t::controllers().about.setNoticesPath(cube::app::AboutInfo::defaultNoticesPath());
    }
    NoticesMissing(const NoticesMissing&) = delete;
    NoticesMissing& operator=(const NoticesMissing&) = delete;
};

// Teaching mode (docs/design/teaching): somebody learning on a device of `kind`,
// at the start of the first course, and nobody when this is gone out of scope.
// The learner store keeps its records in a file of its own, and not the
// machine's.
class Learning {
public:
    explicit Learning(cube::platform::platform_info::DeviceKind kind)
        : place_{.kind = kind, .file = QDir(dir_.path()).filePath("learners.txt")} {
        store().open(place_);
        store().forgetEveryone();
        learn().setCourse(cube::app::LearnController::Cube3);
    }
    ~Learning() {
        app_state("closeLessonPanel");
        learn().endCelebration();
        store().forgetEveryone();
        store().open(cube::app::LearnerStore::thisDevice());
        store().forgetEveryone();
        learn().setCourse(cube::app::LearnController::Cube3);
    }
    Learning(const Learning&) = delete;
    Learning& operator=(const Learning&) = delete;
    Learning(Learning&&) = delete;
    Learning& operator=(Learning&&) = delete;

    [[nodiscard]] static cube::app::LearnerStore& store() { return t::controllers().learners; }
    [[nodiscard]] static cube::app::LearnController& learn() { return t::controllers().learn; }

    // A function of AppState (its panels and its screens), with the panel it is
    // called for if there is one.
    static void app_state(const char* function, const QString& argument = {}) {
        auto* state = t::engine().singletonInstance<QObject*>("Cubeulator", "AppState");
        REQUIRE(state != nullptr);
        INFO(function);
        if (argument.isEmpty()) {
            REQUIRE(QMetaObject::invokeMethod(state, function));
        } else {
            REQUIRE(QMetaObject::invokeMethod(state, function, Q_ARG(QVariant, argument)));
        }
    }

private:
    QTemporaryDir dir_;
    cube::app::LearnerStore::Place place_;
};

// Who wants to learn?, asking to pick a picture, for someone new or for the one who
// is learning.
void picking_a_picture(Screen& screen) {
    REQUIRE(QMetaObject::invokeMethod(screen.item(), "startChoosing",
                                      Q_ARG(QVariant, QVariant(QStringLiteral("add")))));
}
void picking_their_own(Screen& screen) {
    REQUIRE(QMetaObject::invokeMethod(screen.item(), "startChoosing",
                                      Q_ARG(QVariant, QVariant(QStringLiteral("picture")))));
}
// The path, and a lesson, turned to the page where the learner makes the
// turns on the cube on the screen.
void turning_the_cube(Screen& screen) {
    REQUIRE(QMetaObject::invokeMethod(screen.item(), "tryTurning"));
}

// What is done with a screen of Teaching mode in one of its states: the screen's
// type, and what to do to it once it is made.
using TeachingScreens = std::function<void(const char*, const std::function<void(Screen&)>&)>;

// Every screen of Teaching mode, each in the states that change what is on it:
// who is learning, the path of each course (new, begun and done), each of the
// thirteen lessons, the first of each course on its second page, each lesson
// under each of the panels that go over it, and the celebrations. The panels
// start where they start with no camera.
void each_teaching_screen(const TeachingScreens& hold) {
    using cube::app::LearnController;
    using cube::platform::platform_info::DeviceKind;
    constexpr int kLessons = 13;
    constexpr int kLastOf3x3 = LearnController::TwistCorners3;
    constexpr int kLastOf2x2 = LearnController::TwistCorners2;

    {
        // A family's device: a card each, and who is learning with only one.
        const Learning learning(DeviceKind::family);
        hold("LearnersScreen", {});
        Learning::store().add(2, QStringLiteral("Ada"));
        Learning::store().add(5, QStringLiteral("Bartholomew-Fitzgerald"));
        hold("LearnersScreen", {});
        hold("LearnersScreen", picking_a_picture);
        hold("LearnersScreen", picking_their_own);
    }
    {
        // The web, where anyone may open it: Good to see you again, and Start from lesson 1.
        const Learning learning(DeviceKind::visitor);
        hold("LearnersScreen", {});
    }

    const Learning learning(DeviceKind::one_person);
    LearnController& learn = Learning::learn();
    // The path: at the start, begun, and the course done, of each course.
    for (const auto course : {LearnController::Cube3, LearnController::Cube2}) {
        learn.setCourse(course);
        const int first = course == LearnController::Cube3 ? 0 : LearnController::Meet2;
        const int last = course == LearnController::Cube3 ? kLastOf3x3 : kLastOf2x2;
        hold("LearnScreen", {});
        learn.tick(first);
        learn.endCelebration();
        hold("LearnScreen", {});
        for (int lesson = first; lesson <= last; ++lesson) {
            learn.tick(lesson);
        }
        learn.endCelebration();
        hold("LearnScreen", {});
    }

    // Each lesson, and the second page of the two that meet the cube.
    Learning::learn().setCourse(LearnController::Cube3);
    for (int lesson = 0; lesson < kLessons; ++lesson) {
        REQUIRE(learn.openLesson(lesson));
        INFO("lesson " << lesson);
        hold("LessonScreen", {});
        if (lesson == LearnController::Meet3 || lesson == LearnController::Meet2) {
            hold("LessonScreen", turning_the_cube);
        }
    }

    // A lesson with each panel over it (Cube check starts looking, Help at its
    // first step, Practice and Coming back where they begin).
    REQUIRE(learn.openLesson(LearnController::WhiteCross));
    for (const char* panel : {"check", "help", "drill", "comeBack"}) {
        INFO("panel " << panel);
        Learning::app_state("openLessonPanel", QString::fromLatin1(panel));
        hold("LessonScreen", {});
        Learning::app_state("closeLessonPanel");
    }

    // The celebrations: a lesson done, the last of a course, and of the other.
    for (const int lesson : {static_cast<int>(LearnController::Daisy), kLastOf3x3, kLastOf2x2}) {
        REQUIRE(learn.openLesson(lesson));
        learn.tick(lesson);
        INFO("celebrating lesson " << lesson);
        hold("LessonScreen", {});
        learn.endCelebration();
    }
}

// Every converted screen, at both sizes, in `language`: no string cut off, run
// off the window or out of its pane, and no label out of its button. The
// pseudo-locale is the proxy for a real translation (40% longer than the
// English); the same checks run on the real languages below.
//
// The screens of the N x N app are in: the entry screen and the colours screen,
// and the solution and solve screens of a 5x5, where the layer words are, the
// solve screen at its longest (a turn of several layers).
//
// The history screen is held with nothing in its list (above, in the first
// pass), with two rows in it, one finished and one left part-way, and with
// history switched off, with those rows and with none.
void holds_the_layout_in(const char* language) {
    have_a_solution();
    holds_the_layout_of(language,
                        {"PermissionScreen", "CompleteScreen", "LaunchScreen", "SettingsScreen",
                         "HistoryScreen", "SolutionScreen", "EntryScreen", "ColoursScreen"});
    // Carrying a solve on: the question, and the advice when the cube does not match.
    holds_the_layout_of(language, {"HoldScreen"});
    holds_the_layout_of(language, {"HoldScreen"}, not_matching);
    have_a_big_solution();
    holds_the_layout_of(language, {"SolutionScreen", "SolveScreen"});
    have_a_wide_solution();
    holds_the_layout_of(language, {"SolveScreen"});
    // A 3x3 the camera read has the way to check its colours as well as the way out.
    have_a_solution();
    holds_the_layout_of(language, {"SolveScreen"}, from_a_scan);
    // The colours screen looking over a scan: a note that the sides may be the wrong way
    // up and one that the camera was unsure of a sticker, a "?" on the sticker, the
    // sides called by their middles, the extra buttons; and with the box for
    // describing a side open, with a description it has refused.
    have_a_scan_to_check();
    holds_the_layout_of(language, {"ColoursScreen"});
    holds_the_layout_of(language, {"ColoursScreen"}, describing_wrongly);
    t::controllers().colours.begin(3);
    holds_the_layout_of(language, {"ColoursScreen"}, describing_wrongly);
    have_a_history();
    {
        // The rows are on the screen: a screen that listed none would pass.
        Screen screen("HistoryScreen", 900, 640);
        REQUIRE(screen.item_named(QStringLiteral("history.row1")) != nullptr);
        REQUIRE(screen.item_named(QStringLiteral("history.row2")) != nullptr);
    }
    holds_the_layout_of(language, {"HistoryScreen"});
    {
        // The solve left part-way is offered on Home, on a card above the two
        // choices: the title, "turn 12 of ...", and its two buttons.
        REQUIRE(t::controllers().history.carryOnId() != 0);
        Screen screen("LaunchScreen", 900, 640);
        REQUIRE(screen.item_named(QStringLiteral("launch.resumeCard")) != nullptr);
        REQUIRE(screen.item_named(QStringLiteral("launch.carryOn")) != nullptr);
        REQUIRE(screen.item_named(QStringLiteral("launch.discard")) != nullptr);
    }
    holds_the_layout_of(language, {"LaunchScreen"});
    {
        // Switched off: with the rows still kept, a notice above the list; and
        // with none, the notice is the whole screen.
        const KeepOff off;
        holds_the_layout_of(language, {"HistoryScreen"});
        t::controllers().history.clear();
        holds_the_layout_of(language, {"HistoryScreen"});
    }
    t::controllers().history.clear();
    // About, and the notices under it: the list, a notice open (at the longest
    // name), and the notices missing.
    holds_the_layout_of(language, {"AboutScreen", "LicencesScreen", "DeveloperScreen"});
    // Help: the list of topics, and each topic open.
    holds_the_layout_of(language, {"HelpScreen"});
    for (const char* topic : {"howItWorks", "scanning", "entering", "holding", "turns", "lost",
                              "cubes", "notation", "keys"}) {
        holds_the_layout_of(language, {"HelpScreen"}, [topic](Screen& screen) {
            INFO("topic " << topic);
            REQUIRE(QMetaObject::invokeMethod(screen.item(), "open",
                                              Q_ARG(QVariant, QVariant(QString(topic)))));
        });
    }
    holds_the_layout_of(language, {"LicencesScreen"}, reading_the_longest_name);
    {
        const NoticesMissing missing;
        holds_the_layout_of(language, {"LicencesScreen"});
    }
}

// Teaching mode's screens in `language`, as `holds_the_layout_in` holds the rest.
void holds_the_teaching_layout_in(const char* language) {
    each_teaching_screen([&](const char* type, const std::function<void(Screen&)>& prepare) {
        holds_the_layout_of(language, {type}, prepare);
    });
}

}  // namespace

// Teaching mode's screens (docs/design/teaching) at the usual size of type, in the
// words they were written in. Its translations are the translation lanes' own
// (docs/i18n-lanes.md): the screens are held at the largest size in English and
// German below.
TEST_CASE("Teaching mode's screens hold English, the words they were written in",
          "[i18n][screen][teaching]") {
    holds_the_teaching_layout_in("en");
}

// The same screens in every other language, at the usual size of type. Teaching mode's words
// are English in each of them until the translation lanes reach it, and the layout is the
// language's own all the same: mirrored in Hebrew, Arabic and Yiddish, with the face of
// Japanese and Chinese, and with the pseudo-locale's longer words.
TEST_CASE("Teaching mode's screens hold the pseudo-locale, 40% longer than the English",
          "[i18n][screen][teaching][pseudo]") {
    holds_the_teaching_layout_in("xx");
}

TEST_CASE("Teaching mode's screens hold German, French and Spanish",
          "[i18n][screen][teaching][latin]") {
    for (const char* language : {"de", "fr", "es"}) {
        holds_the_teaching_layout_in(language);
    }
}

TEST_CASE("Teaching mode's screens hold Japanese and Chinese", "[i18n][screen][teaching][cjk]") {
    for (const char* language : {"ja", "zh_CN"}) {
        holds_the_teaching_layout_in(language);
    }
}

TEST_CASE("Teaching mode's screens hold Hebrew, Arabic and Yiddish, mirrored",
          "[i18n][screen][teaching][rtl-real]") {
    for (const char* language : {"he", "ar", "yi"}) {
        holds_the_teaching_layout_in(language);
    }
}

TEST_CASE("every converted screen holds the pseudo-locale without cutting a string off",
          "[i18n][screen][pseudo]") {
    holds_the_layout_in("xx");
}

TEST_CASE("every converted screen holds the real Japanese and Chinese without cutting a string off",
          "[i18n][screen][cjk]") {
    // The drafts, not their proxy: whatever the machine draws Han and kana
    // with, a translated string must fit the box the English was given.
    for (const char* language : {"ja", "zh_CN"}) {
        holds_the_layout_in(language);
    }
}

TEST_CASE(
    "every converted screen holds the real Hebrew, Arabic and Yiddish without cutting a "
    "string off",
    "[i18n][screen][rtl-real]") {
    // The right-to-left drafts, and not the pseudo-locale in their direction:
    // Arabic is joined and set wider than its English, Hebrew narrower, and
    // Yiddish carries points. Whatever the machine draws them with, a
    // translated string must fit the box the English was given, mirrored.
    for (const char* language : {"he", "ar", "yi"}) {
        holds_the_layout_in(language);
    }
}

TEST_CASE(
    "every converted screen holds the real German, French and Spanish without cutting a string off",
    "[i18n][screen][latin]") {
    // The drafts, not their proxy. German is the long one: its compounds
    // ("Vierteldrehung", "Geräteeinstellungen") have no place to break, so a
    // box measured for the English is the likeliest to be cut here.
    for (const char* language : {"de", "fr", "es"}) {
        holds_the_layout_in(language);
    }
}

TEST_CASE("every converted screen holds English, the words the layout was made for",
          "[i18n][screen][english]") {
    // The checks were written against the translations; the English is held to them too, so
    // that a layout that lies one string over another in English is not found only by a
    // reader of a translation.
    holds_the_layout_in("en");
}

namespace {

// Every size of type as large as the app follows the device's text size to
// (Theme.maxTextScale: iOS's largest ordinary setting), for as long as this is
// in scope.
class LargestText {
public:
    LargestText() : theme_(t::engine().singletonInstance<QObject*>("Cubeulator", "Theme")) {
        REQUIRE(theme_ != nullptr);
        const double largest = theme_->property("maxTextScale").toDouble();
        REQUIRE(largest > 1.3);
        REQUIRE(theme_->setProperty("textScale", largest));
    }
    ~LargestText() { theme_->setProperty("textScale", 1.0); }
    LargestText(const LargestText&) = delete;
    LargestText& operator=(const LargestText&) = delete;
    LargestText(LargestText&&) = delete;
    LargestText& operator=(LargestText&&) = delete;

private:
    QObject* theme_;
};

}  // namespace

TEST_CASE("every converted screen holds English at the largest text the app follows",
          "[i18n][screen][larger-text]") {
    const LargestText largest;
    holds_the_layout_in("en");
    holds_the_teaching_layout_in("en");
}

TEST_CASE("every converted screen holds German at the largest text the app follows",
          "[i18n][screen][larger-text]") {
    // The longest words at the largest size.
    const LargestText largest;
    holds_the_layout_in("de");
    holds_the_teaching_layout_in("de");
}

namespace {

// The size of type of every string on the screen that is on show, in the order
// the strings were made, each with the string.
[[nodiscard]] std::vector<std::pair<QString, int>> type_sizes(const Screen& screen) {
    std::vector<std::pair<QString, int>> sizes;
    for (QQuickItem* text : screen.find_all("QQuickText")) {
        const QString shown = text->property("text").toString();
        if (!shown.isEmpty()) {
            sizes.emplace_back(shown, text->property("font").value<QFont>().pixelSize());
        }
    }
    return sizes;
}

}  // namespace

// Held by the layout tests above only where a size of type is as large as it
// should be: a size left out of Theme.px() is the same at the largest text, and
// the screen holds it there all the same. So every string is read at both.
TEST_CASE("every size of type on Teaching mode's screens follows the device's text size",
          "[i18n][screen][larger-text]") {
    in_language("en");
    int compared = 0;
    each_teaching_screen([&](const char* type, const std::function<void(Screen&)>& prepare) {
        for (const auto& [width, height] : {std::pair{900, 640}, std::pair{390, 780}}) {
            const auto sizes_at = [&](bool largest_text) {
                std::optional<LargestText> largest;
                if (largest_text) {
                    largest.emplace();
                }
                Screen screen(type, width, height);
                if (prepare) {
                    prepare(screen);
                    screen.settle();
                }
                return type_sizes(screen);
            };
            const auto usual = sizes_at(false);
            const auto larger = sizes_at(true);
            INFO(type << ", " << width << "x" << height);
            // By the words, a word said in more than one size (a lesson's name in
            // the bar and on the path) with its sizes in order: what a screen says
            // while it waits (the camera of Cube check starting, or looking) is
            // not the same at the two.
            const auto by_words = [](const std::vector<std::pair<QString, int>>& all) {
                std::map<QString, std::vector<int>> sizes;
                for (const auto& [words, size] : all) {
                    sizes[words].push_back(size);
                }
                for (auto& entry : sizes) {
                    std::sort(entry.second.begin(), entry.second.end());
                }
                return sizes;
            };
            const auto at_usual = by_words(usual);
            const auto at_larger = by_words(larger);
            for (const auto& [words, sizes] : at_usual) {
                const auto found = at_larger.find(words);
                if (found == at_larger.end() || found->second.size() != sizes.size()) {
                    continue;
                }
                INFO("text: " << str(words));
                for (std::size_t i = 0; i < sizes.size(); ++i) {
                    // 1.35 times as large, to the pixel or to the rounding of one that
                    // is worked out (a picture's size).
                    CHECK(std::abs(found->second[i] - std::lround(sizes[i] * 1.35)) <= 1);
                    ++compared;
                }
            }
        }
    });
    CHECK(compared > 500);
}

namespace {

// The texts that are direct children of `parent`, visible or not, in the order they were made.
[[nodiscard]] QList<QQuickItem*> texts_in(const QQuickItem* parent) {
    QList<QQuickItem*> found;
    for (QQuickItem* child : parent->childItems()) {
        if (child->inherits("QQuickText")) {
            found.append(child);
        }
    }
    return found;
}

[[nodiscard]] QString words_of(const char* id) {
    return qtTrId(id);
}

// The scan screen saying `headline` and `guidance` in its status panel. The words its state
// chooses between are not the ones the default state says, and the state cannot be set from
// here, so the strings are put where the screen puts them.
void saying_on_the_scan(Screen& screen, const QString& headline, const QString& guidance) {
    const QQuickItem* status = screen.find("scan.status");
    REQUIRE(status != nullptr);
    // The panel holds one column, which holds the headline and the guidance.
    const QList<QQuickItem*> column = status->childItems();
    REQUIRE_FALSE(column.isEmpty());
    const QList<QQuickItem*> lines = texts_in(column.first());
    REQUIRE(lines.size() == 2);
    if (!headline.isEmpty()) {
        lines[0]->setProperty("text", headline);
    }
    if (!guidance.isEmpty()) {
        lines[1]->setProperty("text", guidance);
    }
    screen.settle();
}

// The solve screen of a 3x3 the camera read, saying `words` where the camera's words go. They are
// only said while a camera view is on the screen, which these tests have not got: say so.
void with_camera_words(Screen& screen, const QString& words) {
    from_a_scan(screen);
    QQuickItem* item = screen.find("solve.words");
    REQUIRE(item != nullptr);
    item->setProperty("text", words);
    item->setProperty("visible", true);
    screen.settle();
}

// The solve screen with the note that the cube is not as the solution has it on show, as it is when
// the camera sees a turn that was not asked for: `title` over `words`, and the way out.
void with_a_mistake(Screen& screen, const QString& title, const QString& words) {
    from_a_scan(screen);
    const QQuickItem* rescan = screen.find("solve.rescanFromNote");
    REQUIRE(rescan != nullptr);
    QQuickItem* column = rescan->parentItem();
    REQUIRE(column != nullptr);
    QQuickItem* note = column->parentItem();
    REQUIRE(note != nullptr);
    const QList<QQuickItem*> lines = texts_in(column);
    REQUIRE(lines.size() == 2);
    lines[0]->setProperty("text", title);
    lines[1]->setProperty("text", words);
    note->setProperty("visible", true);
    screen.settle();
}

// The solve screen while its picture has swung round behind the cube: the note that says only the
// view has turned.
void with_the_view_turned(Screen& screen) {
    from_a_scan(screen);
    QQuickItem* note_line = nullptr;
    for (QQuickItem* item : screen.item()->findChildren<QQuickItem*>()) {
        if (item->inherits("QQuickText") &&
            item->property("text").toString() == words_of("solve.view.note")) {
            note_line = item;
        }
    }
    REQUIRE(note_line != nullptr);
    QQuickItem* column = note_line->parentItem();
    REQUIRE(column != nullptr);
    QQuickItem* note = column->parentItem();
    REQUIRE(note != nullptr);
    const QList<QQuickItem*> lines = texts_in(column);
    REQUIRE(lines.size() == 2);
    lines[0]->setProperty("text", words_of("solve.view.behind"));
    note->setProperty("opacity", 1);
    note->setProperty("visible", true);
    screen.settle();
}

// The hold line as it reads once the camera has seen the cube held, in the longest colours.
void with_the_cube_seen_held(Screen& screen) {
    from_a_scan(screen);
    const QString asked = screen.item()->property("holdWords").toString();
    QQuickItem* line = nullptr;
    for (QQuickItem* item : screen.item()->findChildren<QQuickItem*>()) {
        if (item->inherits("QQuickText") && item->property("text").toString() == asked) {
            line = item;
        }
    }
    REQUIRE(line != nullptr);
    line->setProperty("text",
                      words_of("solve.holdLine.holding")
                          .arg(words_of("colour.word.orange"), words_of("colour.word.yellow")));
    screen.settle();
}

constexpr std::initializer_list<const char*> kEveryLanguage = {"en", "xx",    "de", "fr", "es",
                                                               "ja", "zh_CN", "he", "ar", "yi"};

}  // namespace

// The scan screen is one of the converted screens: its words ask for their ids, and the screen is
// held as the others are. What it says depends on what the camera sees, which a test cannot make it
// see, so the words its states choose between are put in its status panel one by one and each is
// held to the same checks, in English, the pseudo-locale and every draft, at both sizes.
//
// The pseudo-locale is held on the panel and not on the row of size buttons (Auto, 2x2 ... 5x5):
// it pads each of those short labels by 40% and brackets it, which no language does, and five of
// them are wider than a phone. The nine real languages and English are held on the whole screen.
TEST_CASE("the scan screen holds every headline and every line of guidance it has",
          "[i18n][screen][scan]") {
    // At the usual text size in every language, and at the largest in the one
    // the words were written in and the longest of the others.
    const bool largest_text = GENERATE(false, true);
    std::optional<LargestText> largest;
    if (largest_text) {
        largest.emplace();
    }
    CAPTURE(largest_text);
    for (const char* language : kEveryLanguage) {
        const std::string_view code(language);
        if (largest_text && code != "en" && code != "de") {
            continue;
        }
        const bool pseudo = std::string_view(language) == "xx";
        const auto say = [&](const QString& headline, const QString& guidance) {
            holds_the_layout_of(language, {"DirectScanScreen"}, [&](Screen& screen) {
                if (pseudo) {
                    QQuickItem* sizes = screen.find("scan.sizes");
                    REQUIRE(sizes != nullptr);
                    sizes->setProperty("visible", false);
                }
                saying_on_the_scan(screen, headline, guidance);
            });
        };
        say({}, {});
        for (const char* id :
             {"scan.title.cameraUnavailable", "scan.title.starting", "scan.title.complete"}) {
            say(words_of(id), {});
        }
        say(words_of("scan.title.progress").arg(QStringLiteral("5")), {});
        for (const char* id : {"scan.guide.settling", "scan.guide.first", "scan.guide.inView",
                               "scan.guide.reading", "scan.guide.next", "scan.guide.conflict",
                               "scan.guide.ambiguous", "scan.guide.complete",
                               "scan.camera.error.notFound", "scan.camera.error.startFailed"}) {
            say({}, words_of(id));
        }
        say({}, words_of("scan.guide.ambiguousCorner")
                    .arg(words_of("colour.orange"), words_of("colour.yellow"),
                         words_of("colour.green")));
    }
}

// The same for the solve screen's own words that its default state does not say: what the camera
// says under the move, the note when the cube is not as the solution has it, the note when only the
// view has turned, and the hold line once the camera has seen the cube held; and each stage opened
// out in the list, since the sentence under a stage's name is the longest of what the list says
// and the screen opens at the first stage only.
//
// "press Next turn after this move", the 3x3's sentence for a side the camera cannot see, fills the
// three lines the camera's words have in English. The pseudo-locale's 40% more cannot fit three
// lines, and no real language is that much longer (each is held), so it is left out there.
TEST_CASE("the solve screen holds the words only a state of it has",
          "[i18n][screen][solve-states]") {
    for (const char* language : kEveryLanguage) {
        have_a_solution();
        const bool pseudo = std::string_view(language) == "xx";
        for (const char* id :
             {"solve.camera.matched", "solve.camera.sideHidden", "solve.camera.matchedMove",
              "solve.camera.unsure", "solve.camera.wrongMove", "solve.camera.wrongSide",
              "solve.camera.showAgain", "solve.camera.holdAny", "scan.title.cameraUnavailable"}) {
            if (pseudo && std::string_view(id) == "solve.camera.sideHidden") {
                continue;
            }
            holds_the_layout_of(language, {"SolveScreen"},
                                [&](Screen& screen) { with_camera_words(screen, words_of(id)); });
        }
        holds_the_layout_of(language, {"SolveScreen"}, [&](Screen& screen) {
            with_a_mistake(
                screen, words_of("solve.mistake.title.move"),
                words_of("solve.mistake.wayWrong").arg(words_of("solve.theSide.orange")));
        });
        holds_the_layout_of(language, {"SolveScreen"}, [&](Screen& screen) {
            with_a_mistake(
                screen, words_of("solve.mistake.title.move"),
                words_of("solve.mistake.sideWrong")
                    .arg(words_of("solve.theSide.orange"), words_of("solve.mistake.place.right")));
        });
        holds_the_layout_of(language, {"SolveScreen"}, [&](Screen& screen) {
            with_a_mistake(screen, words_of("solve.mistake.title.side"),
                           words_of("solve.mistake.unknown"));
        });
        holds_the_layout_of(language, {"SolveScreen"}, with_the_view_turned);
        holds_the_layout_of(language, {"SolveScreen"}, with_the_cube_seen_held);

        // Each stage of the solution as the stage list opens it out: wide, its row grows; narrow,
        // it is the words under the stage's name.
        SolveController& solve = t::controllers().solve;
        int stages_held = 0;
        for (const QVariant& range : solve.stageRanges()) {
            const QVariantMap stage = range.toMap();
            if (stage.value(QStringLiteral("endIndex")).toInt() <=
                stage.value(QStringLiteral("startIndex")).toInt()) {
                continue;
            }
            solve.goToMove(stage.value(QStringLiteral("startIndex")).toInt());
            holds_the_layout_of(language, {"SolveScreen"}, from_a_scan);
            ++stages_held;
        }
        // The stages this solution has moves in: a loop that held none would pass.
        CHECK(stages_held >= 3);
        solve.goToMove(0);
        t::controllers().history.clear();
    }
}

// The panel under the cube on a phone's solve screen. A cube bigger than a 3x3 has more in
// it than a 3x3 does (the label over the methods, and the way to skip to the 3x3 stage), and
// when the stage's room for it was a number for a 3x3 the skip button sat over the stage's
// name and what it asks, in English as much as in any other language. Held at the heights of
// phones, short and tall, in English, the pseudo-locale and every real language, at the
// longest words the screen has: nothing in the panel is drawn over anything else, nor is the
// cube, and the cube is not made smaller than it can be followed at to make room.
TEST_CASE("the solve screen holds its panel at the sizes of phones for a 3x3 and a 5x5",
          "[i18n][screen][solve-panel]") {
    const bool largest_text = GENERATE(false, true);
    std::optional<LargestText> largest;
    if (largest_text) {
        largest.emplace();
    }
    CAPTURE(largest_text);
    struct Size {
        int w;
        int h;
    };
    constexpr Size phones[] = {{360, 640}, {390, 780}, {412, 915}};
    constexpr double least_cube = 150;
    // A 3x3, a 5x5, and a 5x5 at a turn of several layers, which has the longest words.
    for (const int cube_kind : {0, 1, 2}) {
        if (cube_kind == 0) {
            have_a_solution();
        } else if (cube_kind == 1) {
            have_a_big_solution();
        } else {
            have_a_wide_solution();
        }
        // A 3x3 is also held as the camera read it, with the way to look its colours over.
        for (const bool scanned : {false, true}) {
            if (scanned && cube_kind != 0) {
                continue;
            }
            for (const char* language :
                 {"en", "xx", "he", "ar", "yi", "de", "fr", "es", "ja", "zh_CN"}) {
                const std::string_view code(language);
                if (largest_text && code != "en" && code != "de") {
                    continue;
                }
                in_language(language);
                for (const Size& size : phones) {
                    Screen screen("SolveScreen", size.w, size.h);
                    if (scanned) {
                        from_a_scan(screen);
                    }
                    INFO(language << ", " << size.w << "x" << size.h << ", "
                                  << (cube_kind == 0   ? (scanned ? "a 3x3 from a scan" : "a 3x3")
                                      : cube_kind == 1 ? "a 5x5"
                                                       : "a 5x5, a turn of several layers"));
                    for (const QString& over : screen.drawn_over_each_other({"solve.cube"})) {
                        FAIL_CHECK("drawn over each other: " << str(over));
                    }
                    const QQuickItem* cube = screen.find("solve.cube");
                    REQUIRE(cube != nullptr);
                    CHECK(cube->width() >= least_cube - 0.5);
                    // The skip is there to be pressed: on the screen, whole. (A 3x3 has none.)
                    const QQuickItem* skip = screen.find("solve.skip.button");
                    REQUIRE(skip != nullptr);
                    CHECK(skip->isVisible() == (cube_kind != 0));
                    if (skip->isVisible()) {
                        const QRectF at = skip->mapRectToItem(
                            screen.item(), QRectF(0, 0, skip->width(), skip->height()));
                        CHECK(at.bottom() <= size.h + 0.5);
                    }
                    // So is the way to look the colours over: on the screen, whole.
                    if (scanned) {
                        const QQuickItem* check = screen.find("solve.checkColours");
                        REQUIRE(check != nullptr);
                        const QRectF at = check->mapRectToItem(
                            screen.item(), QRectF(0, 0, check->width(), check->height()));
                        CHECK(at.bottom() <= size.h + 0.5);
                        CHECK(at.left() >= -0.5);
                        CHECK(at.right() <= size.w + 0.5);
                    }
                }
            }
        }
    }
}

TEST_CASE("the face follows the app's language for Japanese and Chinese, and back",
          "[i18n][screen][face]") {
    // Japanese and Chinese share code points and not shapes. A family left to
    // glyph fallback draws one in the other's forms, so Theme names it by the
    // language (docs/design/platforms.md, "Fonts"). One probe, made in English,
    // read again after each switch: the binding is live.
    in_language("en");
    QQmlComponent component(&t::engine());
    component.setData(
        "import QtQuick\nimport Cubeulator\nItem { property string face: Theme.fontHeading }",
        QUrl(QStringLiteral("qrc:/i18n_test_face.qml")));
    REQUIRE_FALSE(component.isError());
    std::unique_ptr<QObject> probe(component.create());
    REQUIRE(probe != nullptr);
    auto face = [&](const char* code) {
        in_language(code);
        return probe->property("face").toString();
    };
    const QStringList installed = QFontDatabase::families();
    auto has_any = [&](std::initializer_list<const char*> names) {
        for (const char* name : names) {
            if (installed.contains(QLatin1String(name))) {
                return true;
            }
        }
        return false;
    };

    CHECK(face("en") == QLatin1String("Archivo"));

    const QString ja = face("ja");
    const QString zh = face("zh_CN");
    INFO("ja: " << str(ja) << ", zh_CN: " << str(zh));
    // Whatever it names exists on this machine: a family that is not installed
    // would be glyph fallback again, under a name.
    for (const QString& chosen : {ja, zh}) {
        CHECK((chosen == QLatin1String("Archivo") || installed.contains(chosen)));
    }
    // Where the machine has a face for a language, that is the one chosen.
    if (has_any(
            {"Yu Gothic UI", "Meiryo UI", "Hiragino Sans", "Noto Sans CJK JP", "Noto Sans JP"})) {
        CHECK(ja != QLatin1String("Archivo"));
    }
    if (has_any({"Microsoft YaHei UI", "Microsoft YaHei", "PingFang SC", "Noto Sans CJK SC",
                 "Noto Sans SC"})) {
        CHECK(zh != QLatin1String("Archivo"));
    }
    // And they are not the same face: that is the point.
    if (ja != QLatin1String("Archivo") && zh != QLatin1String("Archivo")) {
        CHECK(ja != zh);
    }

    // Every other language keeps Archivo, and a switch back is live. (Hebrew,
    // Arabic and Yiddish have no Han-style unification to guard against: the
    // platform's glyph fallback draws them in the face that has the script.)
    for (const char* code : {"de", "he", "ar", "yi", "xx", "en"}) {
        INFO(code);
        CHECK(face(code) == QLatin1String("Archivo"));
    }
}

TEST_CASE("right to left mirrors the layout, and left to right puts it back",
          "[i18n][screen][rtl]") {
    // The permission screen's wide layout: the copy and the buttons in the
    // leading half, the reassurances in the trailing half.
    in_language("en");
    Screen screen("PermissionScreen", 900, 640);
    const PermissionWords words(screen);
    QQuickItem* act = screen.button(words.act());
    REQUIRE(act != nullptr);
    CHECK(screen.left_of(act) < screen.item()->width() / 2);

    for (const char* code : {"he", "ar", "yi"}) {
        INFO(code);
        in_language(code);
        screen.settle();
        act = screen.button(words.act());
        REQUIRE(act != nullptr);
        CHECK(screen.left_of(act) > screen.item()->width() / 2);
    }

    // A left-to-right language that is not English. German is translated (a
    // draft), so the button is found by the words the language gives it, not
    // by the English the right-to-left three still show.
    in_language("de");
    screen.settle();
    act = screen.button(words.act());
    REQUIRE(act != nullptr);
    CHECK(screen.left_of(act) < screen.item()->width() / 2);
}

TEST_CASE("the cube view is not mirrored, however the screen around it is",
          "[i18n][screen][rtl][cube]") {
    in_language("he");
    Screen screen("CompleteScreen", 900, 640);
    // The screen is mirrored...
    CHECK(screen.mirrored_under(screen.item()));
    // ...and the solved cube it draws is not.
    QList<QQuickItem*> cubes;
    for (QQuickItem* item : screen.find_all("QQuickItem")) {
        const QString cls = QString::fromLatin1(item->metaObject()->className());
        // The screen's own inline component wraps CubeView; QML names the
        // class after the type.
        if (cls.startsWith(QLatin1String("CubeView")) ||
            cls.startsWith(QLatin1String("BobbingCube"))) {
            cubes.append(item);
        }
    }
    REQUIRE_FALSE(cubes.isEmpty());
    for (QQuickItem* cube : cubes) {
        CHECK_FALSE(screen.mirrored_under(cube));
    }
    in_language("en");
}

TEST_CASE("the solution screen mirrors for a right-to-left language, and its cube does not",
          "[i18n][screen][rtl][solution]") {
    have_a_solution();
    in_language("he");
    Screen screen("SolutionScreen", 900, 640);
    CHECK(screen.mirrored_under(screen.item()));
    // The list is in the pane the layout trails to: on the left.
    QQuickItem* list = nullptr;
    QList<QQuickItem*> cubes;
    for (QQuickItem* item : screen.find_all("QQuickItem")) {
        if (item->objectName() == QLatin1String("solution.list")) {
            list = item;
        }
        if (QString::fromLatin1(item->metaObject()->className())
                .startsWith(QLatin1String("Cube3DView"))) {
            cubes.append(item);
        }
    }
    REQUIRE(list != nullptr);
    REQUIRE_FALSE(cubes.isEmpty());
    CHECK(screen.left_of(list) < screen.item()->width() / 2);
    for (QQuickItem* cube : cubes) {
        CHECK(screen.left_of(cube) > screen.item()->width() / 2 - 1);
        CHECK_FALSE(screen.mirrored_under(cube));
    }
    in_language("en");
}

// The 3D cube is proved by reading its stickers back out of the scene, as
// the solve lane's own cube tests do - here under a mirrored root, in a
// right-to-left language, with nobody having opted the view out.
namespace {

constexpr auto kMirroredCube = R"QML(
import QtQuick
import Cubeulator
Item {
    LayoutMirroring.enabled: LanguageManager.rtl
    LayoutMirroring.childrenInherit: true
    property alias view: view
    Cube3DView {
        id: view
        property int played: 0
        onMovePlayed: played += 1
        autoRotate: false
        interactive: false
        homeRotation: Qt.vector3d(0, 0, 0)
    }
}
)QML";

[[nodiscard]] QColor paint(Color colour) {
    switch (colour) {
        case Color::White:
            return {250, 250, 250};
        case Color::Yellow:
            return {240, 220, 0};
        case Color::Green:
            return {0, 160, 60};
        case Color::Blue:
            return {0, 70, 200};
        case Color::Orange:
            return {250, 120, 0};
        case Color::Red:
            return {200, 0, 30};
    }
    return {};
}

// A fresh JavaScript object each time, as the screens assign it; a QVariantMap
// would not repaint an unchanged cube on Qt 6.12. See cube::test::painting().
[[nodiscard]] QVariant painting(const Cube& cube) {
    return QVariant::fromValue(cube::test::painting(t::engine(), cube, &paint));
}

}  // namespace

TEST_CASE(
    "in a right-to-left language the 3D cube is the solver's cube and every turn goes the solver's "
    "way",
    "[i18n][screen][rtl][cube]") {
    in_language("ar");
    REQUIRE(QGuiApplication::layoutDirection() == Qt::RightToLeft);

    QQmlComponent component(&t::engine());
    component.setData(kMirroredCube, QUrl(QStringLiteral("qrc:/i18n_test_cube.qml")));
    INFO(str(component.errorString()));
    REQUIRE_FALSE(component.isError());
    std::unique_ptr<QQuickItem> root(qobject_cast<QQuickItem*>(component.create()));
    REQUIRE(root != nullptr);
    QQuickItem* view = root->property("view").value<QQuickItem*>();
    REQUIRE(view != nullptr);
    REQUIRE(view->setProperty("turnDuration", 40));

    // The control: this root is mirrored. If it were not, the rest would
    // prove nothing about mirroring.
    QQmlComponent probe(&t::engine());
    probe.setData("import QtQuick\nItem { property bool mirrored: LayoutMirroring.enabled }",
                  QUrl(QStringLiteral("qrc:/i18n_test_probe2.qml")));
    std::unique_ptr<QQuickItem> mirrored_probe(qobject_cast<QQuickItem*>(probe.create()));
    mirrored_probe->setParentItem(root.get());
    REQUIRE(mirrored_probe->property("mirrored").toBool());

    const Cube cube = cube::solver::random_scramble(77);
    REQUIRE(view->setProperty("faceletColors", painting(cube)));
    CHECK(cube::test::shows(view, cube, &paint));
    // A check that could not fail would prove nothing.
    CHECK_FALSE(cube::test::shows(view, cube.apply(Move{Face::R, 1}), &paint));

    for (const Move move : all_moves()) {
        INFO("move " << cube::solver::to_string(move));
        REQUIRE(view->setProperty("faceletColors", painting(cube)));
        REQUIRE(cube::test::shows(view, cube, &paint));
        const int before = view->property("played").toInt();
        QVariant started;
        REQUIRE(QMetaObject::invokeMethod(view, "playMove", Q_RETURN_ARG(QVariant, started),
                                          Q_ARG(QVariant, letter(move.face)),
                                          Q_ARG(QVariant, move.turns)));
        REQUIRE(started.toBool());
        REQUIRE(wait_for([&]() { return view->property("played").toInt() > before; }));
        // The layer turned the way the solver turns it: the stickers read
        // back are the solver's cube after the move, not its mirror image.
        CHECK(cube::test::shows(view, cube.apply(move), &paint));
    }

    in_language("en");
}

// AppButton on its own: a label wraps in the room it is given and takes its
// whole width again when the room comes back; a label is never wider than the
// box it is set in, in any script (a button sized by one measurement of the
// string and a text laid out by another is how a chip came to run a pixel past
// its row).
namespace {

[[nodiscard]] std::unique_ptr<QQuickItem> make_button(const QString& text, double max_width) {
    QQmlComponent component(&t::engine());
    component.setData(R"QML(
        import QtQuick
        import Cubeulator
        AppButton {}
    )QML",
                      QUrl(QStringLiteral("qrc:/i18n_test_button.qml")));
    REQUIRE_FALSE(component.isError());
    std::unique_ptr<QQuickItem> button(qobject_cast<QQuickItem*>(component.create()));
    REQUIRE(button != nullptr);
    REQUIRE(button->setProperty("text", text));
    REQUIRE(button->setProperty("maxWidth", max_width));
    QCoreApplication::processEvents();
    return button;
}

[[nodiscard]] QQuickItem* label_of(QQuickItem* button) {
    QQuickItem* found = nullptr;
    std::function<void(QQuickItem*)> walk = [&](QQuickItem* item) {
        if (found == nullptr && item->inherits("QQuickText")) {
            found = item;
        }
        for (QQuickItem* child : item->childItems()) {
            walk(child);
        }
    };
    walk(button);
    return found;
}

}  // namespace

TEST_CASE("a button wraps in a narrow room and takes its whole width again in a wide one",
          "[i18n][screen][button]") {
    const QString text = QStringLiteral("Same as this device (Deutsch) and rather more besides");
    auto button = make_button(text, -1);
    QQuickItem* label = label_of(button.get());
    REQUIRE(label != nullptr);

    // Room to spare: one line, as wide as the label.
    const double whole = button->width();
    const double one_line = label->height();
    CHECK(whole > 200);
    CHECK(label->property("contentWidth").toDouble() <= label->width() + 0.5);

    // A narrow room: the same label on more lines, the button no wider than it
    // was told, nothing wider than the box it is in.
    REQUIRE(button->setProperty("maxWidth", 160.0));
    QCoreApplication::processEvents();
    CHECK(button->width() <= 160.5);
    CHECK(label->height() > one_line * 1.5);
    CHECK(label->property("contentWidth").toDouble() <= label->width() + 0.5);
    CHECK(button->height() >= label->height());

    // And the room comes back: the whole label on one line again, which is
    // what a window being widened does to a chip row.
    REQUIRE(button->setProperty("maxWidth", 600.0));
    QCoreApplication::processEvents();
    CHECK(button->width() == whole);
    CHECK(label->height() == one_line);
    CHECK(button->height() == 44);
}

TEST_CASE("a label is not wider than the box it is set in, in any of the nine scripts",
          "[i18n][screen][button]") {
    // The nine languages, each in itself, as the language row shows them, and
    // the longest of the interface strings in a script that shapes (Arabic).
    const QStringList names = {
        QStringLiteral("English"), QStringLiteral("Deutsch"), QStringLiteral("Français"),
        QStringLiteral("Español"), QStringLiteral("日本語"),  QStringLiteral("简体中文"),
        QStringLiteral("עברית"),   QStringLiteral("العربية"), QStringLiteral("יידיש")};
    for (const QString& name : names) {
        for (const double max_width : {-1.0, 60.0}) {
            INFO(name.toStdString() << " in " << max_width);
            auto button = make_button(name, max_width);
            QQuickItem* label = label_of(button.get());
            REQUIRE(label != nullptr);
            CHECK(label->property("contentWidth").toDouble() <= label->width() + 0.5);
            // And the button holds the label: nothing hangs out of it.
            CHECK(label->width() <= button->width() + 0.5);
        }
    }
}

// What About and Licences say, in the app's language: the name and the build's
// version, the publisher, and a row for Cubeulator itself and each component, by
// the name the build gave it. What is on show is what the build generated.
TEST_CASE("About names the app, its version and its publisher; Licences lists what ships",
          "[i18n][screen][about]") {
    in_language("en");
    {
        const Screen about("AboutScreen", 900, 640);
        const QStringList shown = about.texts();
        const QString version =
            qtTrId("about.version").arg(t::controllers().about.displayVersion());
        CHECK(shown.contains(QStringLiteral("Cubeulator")));
        CHECK(shown.contains(qtTrId("about.what")));
        CHECK(about.item_named(QStringLiteral("about.version")) != nullptr);
        CHECK(about.item_named(QStringLiteral("about.version"))->property("text").toString() ==
              version);
        CHECK(about.item_named(QStringLiteral("about.author"))->property("text").toString() ==
              qtTrId("about.author").arg(t::controllers().about.publisher()));
        // The GPL's notices: the licence, and that there is no warranty.
        CHECK(shown.contains(qtTrId("about.licence.binary")));
        CHECK(shown.contains(qtTrId("about.warranty")));
        CHECK(shown.contains(qtTrId("about.licences")));
        CHECK(shown.contains(qtTrId("about.source")));
        // The address is shown whole, so that it can be read and typed.
        CHECK(shown.contains(t::controllers().about.sourceUrl()));
    }
    {
        // What it was built for and from, and the row for a fault report, with
        // what goes into it said underneath.
        const Screen about("AboutScreen", 900, 640);
        CHECK(about.item_named(QStringLiteral("about.build"))->property("text").toString() ==
              qtTrId("about.build")
                  .arg(t::controllers().about.buildPlatform())
                  .arg(t::controllers().about.buildRevision()));
        CHECK(about.texts().contains(qtTrId("about.copyDetails")));
        CHECK(about.texts().contains(qtTrId("about.copyDetails.note")));
    }
    {
        const Screen licences("LicencesScreen", 900, 640);
        const QStringList shown = licences.texts();
        CHECK(shown.contains(qtTrId("licences.title")));
        CHECK(shown.contains(qtTrId("licences.intro")));
        // Cubeulator's own row, by its translated name (it is the app's), and
        // the first component by the name the build gave it.
        CHECK(shown.contains(qtTrId("licences.own")));
        const QVariantList components = t::controllers().about.components();
        REQUIRE_FALSE(components.isEmpty());
        CHECK(shown.contains(components.first().toMap().value("name").toString()));
    }
}

// A notice is a legal text in the words its authors chose, never translated and
// set left to right, in a right-to-left language as in any other; the heading and
// the chrome around it are the app's and are mirrored.
TEST_CASE("a notice stays left to right in a right-to-left language", "[i18n][screen][about]") {
    for (const char* language : {"he", "ar", "yi"}) {
        in_language(language);
        INFO(language);
        Screen licences("LicencesScreen", 900, 640);
        REQUIRE(QMetaObject::invokeMethod(licences.item(), "open", Q_ARG(QVariant, QVariant(1))));
        licences.settle();
        QQuickItem* notice = licences.item_named(QStringLiteral("licences.text"));
        REQUIRE(notice != nullptr);
        CHECK(notice->property("effectiveHorizontalAlignment").toInt() ==
              static_cast<int>(Qt::AlignLeft));
        // The text is what the build generated, not a translation of it.
        const QVariantList components = t::controllers().about.components();
        CHECK(notice->property("text").toString() ==
              components.at(0).toMap().value("text").toString());
        // The back button is on the trailing side's opposite: at the right edge.
        QQuickItem* back = licences.item_named(QStringLiteral("licences.back"));
        REQUIRE(back != nullptr);
        CHECK(back->mapToItem(licences.item(), QPointF(0, 0)).x() > licences.item()->width() / 2);
    }
    in_language("en");
}

// A picture of a screen in a language, for whoever reviews what the pseudo-locale
// and a right-to-left language look like. Hidden: it writes files, and the
// system tests' screenshot tour (tests/system) is the permanent one.
//
//   CUBE_I18N_SHOT_DIR=out CUBE_I18N_SHOT_SCREEN=LaunchScreen CUBE_I18N_SHOT_LANG=xx //
//   cube_i18n_screen_tests "[.shots]"
//
// CUBE_I18N_SHOT_SIZE=390x780 sets the window, and CUBE_I18N_SHOT_CUBE=5 gives
// the solution and solve screens a 5x5 to show (5wide: one that opens with a
// turn of three layers; 3: a 3x3; history: the history screen two rows, a finished
// 5x5 and one left part-way).
//
// One picture a process: a second grabWindow() with the 3D cube in the scene
// crashed the solve lane's gallery test (docs/app-experience-plan.md, "Two
// hazards").
TEST_CASE("a picture of a screen in a language", "[.shots]") {
    const QString dir = qEnvironmentVariable("CUBE_I18N_SHOT_DIR");
    const QString type =
        qEnvironmentVariable("CUBE_I18N_SHOT_SCREEN", QStringLiteral("LaunchScreen"));
    const QString lang = qEnvironmentVariable("CUBE_I18N_SHOT_LANG", QStringLiteral("en"));
    const QStringList size =
        qEnvironmentVariable("CUBE_I18N_SHOT_SIZE", QStringLiteral("900x640")).split('x');
    REQUIRE_FALSE(dir.isEmpty());
    REQUIRE(size.size() == 2);
    REQUIRE(t::language().preview(lang));
    QCoreApplication::processEvents();
    // The screens that show a solution do so for a 5x5 when asked (CUBE_I18N_SHOT_CUBE=5):
    // that is where the layer words are.
    if (qEnvironmentVariable("CUBE_I18N_SHOT_CUBE") == QLatin1String("3")) {
        have_a_solution();
    } else if (qEnvironmentVariable("CUBE_I18N_SHOT_CUBE") == QLatin1String("5")) {
        have_a_big_solution();
    } else if (qEnvironmentVariable("CUBE_I18N_SHOT_CUBE") == QLatin1String("5wide")) {
        have_a_wide_solution();
    } else if (qEnvironmentVariable("CUBE_I18N_SHOT_CUBE") == QLatin1String("history")) {
        have_a_history();
    }

    // A lesson of Teaching mode (CUBE_I18N_SHOT_LESSON=<number>, 0 to 12), with a panel over
    // it (CUBE_I18N_SHOT_PANEL=check, help, drill or comeBack).
    std::optional<Learning> learning;
    if (const int lesson =
            qEnvironmentVariable("CUBE_I18N_SHOT_LESSON", QStringLiteral("-1")).toInt();
        lesson >= 0) {
        learning.emplace(cube::platform::platform_info::DeviceKind::one_person);
        REQUIRE(Learning::learn().openLesson(lesson));
        if (const QString panel = qEnvironmentVariable("CUBE_I18N_SHOT_PANEL"); !panel.isEmpty()) {
            Learning::app_state("openLessonPanel", panel);
        }
    }

    // At the largest text the app follows (CUBE_I18N_SHOT_LARGEST_TEXT=1), and
    // with a mark on each colour (CUBE_I18N_SHOT_MARKS=1).
    std::optional<LargestText> largest;
    if (qEnvironmentVariableIntValue("CUBE_I18N_SHOT_LARGEST_TEXT") == 1) {
        largest.emplace();
    }
    if (qEnvironmentVariableIntValue("CUBE_I18N_SHOT_MARKS") == 1) {
        auto* theme = t::engine().singletonInstance<QObject*>("Cubeulator", "Theme");
        REQUIRE(theme != nullptr);
        REQUIRE(theme->setProperty("colourMarks", true));
    }

    Screen screen(type, size.at(0).toInt(), size.at(1).toInt());
    // The Licences screen with a notice open (CUBE_I18N_SHOT_OPEN=<row>).
    if (const int row = qEnvironmentVariable("CUBE_I18N_SHOT_OPEN").toInt(); row > 0) {
        REQUIRE(QMetaObject::invokeMethod(screen.item(), "open", Q_ARG(QVariant, QVariant(row))));
        screen.settle();
    }
    // Help at a topic (CUBE_I18N_SHOT_TOPIC=holding).
    if (const QString topic = qEnvironmentVariable("CUBE_I18N_SHOT_TOPIC"); !topic.isEmpty()) {
        REQUIRE(QMetaObject::invokeMethod(screen.item(), "open", Q_ARG(QVariant, QVariant(topic))));
        screen.settle();
    }
    QQuickWindow window;
    screen.show_in(window);
    QCoreApplication::processEvents();
    const QImage image = window.grabWindow();
    REQUIRE_FALSE(image.isNull());
    QDir().mkpath(dir);
    const QString file =
        QStringLiteral("%1/%2_%3_%4x%5.png").arg(dir, type, lang, size.at(0), size.at(1));
    REQUIRE(image.save(file));
    WARN("wrote " << str(file));
}
