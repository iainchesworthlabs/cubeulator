// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
// The dots on the camera in Teaching mode's check, help and practice panels:
// yellow then green, and, where the device asks for things not to be told apart
// by colour alone (Theme.colourMarks), a ring then a disc, as on the scan screen.
#include "camera_preview_support.hpp"
#include "drawn_cube.hpp"
#include "qml_test_app.hpp"

#include <cube/vision/direct_scan.hpp>

#include <catch2/catch_test_macros.hpp>
#include <catch2/generators/catch_generators.hpp>

#include <QColor>
#include <QCoreApplication>
#include <QDir>
#include <QElapsedTimer>
#include <QEventLoop>
#include <QImage>
#include <QList>
#include <QObject>
#include <QPointF>
#include <QQmlComponent>
#include <QQuickItem>
#include <QQuickWindow>
#include <QString>
#include <QVariant>

#include <cmath>
#include <cstddef>
#include <memory>
#include <vector>

namespace {

struct Panel {
    const char* type;
    const char* dot;
    double size;
};

[[nodiscard]] std::unique_ptr<QQuickItem> made(const char* type) {
    QQmlComponent component(&cube::test::qml_engine());
    component.loadFromModule("Cubeulator", type);
    std::unique_ptr<QObject> object(component.create());
    INFO(component.errorString().toStdString());
    auto* item = qobject_cast<QQuickItem*>(object.get());
    REQUIRE(item != nullptr);
    static_cast<void>(object.release());
    item->setSize({390.0, 640.0});
    return std::unique_ptr<QQuickItem>(item);
}

// Theme.colourMarks for one case, and put back after it.
class Marks {
public:
    explicit Marks(bool on)
        : theme_(cube::test::qml_engine().singletonInstance<QObject*>("Cubeulator", "Theme")) {
        REQUIRE(theme_ != nullptr);
        before_ = theme_->property("colourMarks");
        REQUIRE(theme_->setProperty("colourMarks", on));
    }
    ~Marks() { theme_->setProperty("colourMarks", before_); }
    Marks(const Marks&) = delete;
    Marks& operator=(const Marks&) = delete;
    Marks(Marks&&) = delete;
    Marks& operator=(Marks&&) = delete;

private:
    QObject* theme_;
    QVariant before_;
};

// The scan with nothing read, before a case and after it.
class FreshScan {
public:
    FreshScan() : scan_(cube::test::app_controllers().directScan) {
        scan_.setWatching(false);
        scan_.restart();
    }
    ~FreshScan() { scan_.restart(); }
    FreshScan(const FreshScan&) = delete;
    FreshScan& operator=(const FreshScan&) = delete;
    FreshScan(FreshScan&&) = delete;
    FreshScan& operator=(FreshScan&&) = delete;

    void show_side(std::size_t frames) {
        const cv::Mat frame = cube::test::frame_of_side();
        for (std::size_t i = 0; i < frames; ++i) {
            scan_.processFrame(frame);
        }
        REQUIRE(scan_.stickerPoints().size() == 9);
    }
    [[nodiscard]] bool reading() const { return scan_.reading(); }

private:
    cube::app::DirectScan& scan_;
};

[[nodiscard]] QColor fill_of(const QQuickItem& dot) {
    return dot.property("color").value<QColor>();
}

// Whether the ring inside a dot is drawn: its one child.
[[nodiscard]] bool ringed(const QQuickItem& dot) {
    const QList<QQuickItem*> children = dot.childItems();
    REQUIRE(children.size() == 1);
    return children.front()->isVisible();
}

[[nodiscard]] std::vector<QQuickItem*> nine_dots(QQuickItem& panel, const char* name) {
    std::vector<QQuickItem*> dots = cube::test::items_named(&panel, name);
    REQUIRE(dots.size() == 9);
    return dots;
}

const QColor kSeen(0xFF, 0xD2, 0x1F);
const QColor kGood(0x3F, 0xE0, 0x5A);

}  // namespace

TEST_CASE("the dots on a lesson's camera are a ring and then a disc when colour is not enough",
          "[qml][learn][camera-dot]") {
    const Panel panel =
        GENERATE(Panel{"CheckLooking", "check.dot", 14.0}, Panel{"HelpCamera", "help.dot", 12.0},
                 Panel{"DrillCamera", "drill.dot", 12.0});
    const bool marks = GENERATE(false, true);
    CAPTURE(panel.type, marks);

    const Marks asked(marks);
    FreshScan scan;
    const std::unique_ptr<QQuickItem> item = made(panel.type);

    // Seen, and not held long enough to count.
    scan.show_side(1);
    REQUIRE_FALSE(scan.reading());
    std::vector<QPointF> middles;
    for (const QQuickItem* dot : nine_dots(*item, panel.dot)) {
        CHECK(ringed(*dot) == marks);
        if (marks) {
            CHECK(fill_of(*dot).alpha() == 0);
        } else {
            CHECK(fill_of(*dot) == kSeen);
            CHECK(dot->width() == panel.size);
        }
        middles.emplace_back(dot->x() + dot->width() / 2.0, dot->y() + dot->height() / 2.0);
    }

    // Held still: it counts, and the dots are the same with the setting on or off.
    scan.show_side(cube::vision::SideScan::kMinReads + 4);
    REQUIRE(scan.reading());
    const std::vector<QQuickItem*> counting = nine_dots(*item, panel.dot);
    for (std::size_t i = 0; i < counting.size(); ++i) {
        const QQuickItem* dot = counting[i];
        CHECK_FALSE(ringed(*dot));
        CHECK(fill_of(*dot) == kGood);
        CHECK(dot->width() == panel.size);
        // A dot changes about its middle, which stays on the sticker.
        const QPointF middle(dot->x() + dot->width() / 2.0, dot->y() + dot->height() / 2.0);
        CHECK(std::abs(middle.x() - middles[i].x()) < 0.5);
        CHECK(std::abs(middle.y() - middles[i].y()) < 0.5);
    }
}

TEST_CASE("while a lesson follows the turns, its dots are a ring until the cube matches",
          "[qml][learn][camera-dot]") {
    const Panel panel =
        GENERATE(Panel{"HelpCamera", "help.dot", 12.0}, Panel{"DrillCamera", "drill.dot", 12.0});
    CAPTURE(panel.type);

    const Marks asked(true);
    FreshScan scan;
    const std::unique_ptr<QQuickItem> item = made(panel.type);
    REQUIRE(item->setProperty("following", true));

    // Held still, but there is no lesson's cube for it to match.
    scan.show_side(cube::vision::SideScan::kMinReads + 4);
    REQUIRE(scan.reading());
    REQUIRE(cube::test::app_controllers().lessonHeld.sight() != QStringLiteral("matched"));
    for (const QQuickItem* dot : nine_dots(*item, panel.dot)) {
        CHECK(ringed(*dot));
    }
}

// Not a test: each panel's camera with the setting off and on, while a side is
// seen and while it counts, to look at.
//
//   set CUBE_GALLERY_DIR=C:\some\dir
//   cube_qml_tests "[.gallery][camera-dot]"
TEST_CASE("lesson camera dots gallery", "[.gallery][camera-dot]") {
    const QString out = qEnvironmentVariable("CUBE_GALLERY_DIR");
    if (out.isEmpty()) {
        SKIP("set CUBE_GALLERY_DIR to a directory to write the pictures to");
    }
    REQUIRE(QDir().mkpath(out));

    for (const char* type : {"CheckLooking", "HelpCamera", "DrillCamera"}) {
        for (const bool marks : {false, true}) {
            for (const bool counts : {false, true}) {
                const Marks asked(marks);
                FreshScan scan;
                QQuickWindow window;
                window.setFlags(Qt::Tool | Qt::FramelessWindowHint | Qt::WindowDoesNotAcceptFocus);
                window.setPosition(-4000, -4000);
                window.resize(390, 640);
                const std::unique_ptr<QQuickItem> item = made(type);
                item->setParentItem(window.contentItem());
                window.show();
                scan.show_side(counts ? cube::vision::SideScan::kMinReads + 4 : 1);

                QElapsedTimer waited;
                waited.start();
                while (waited.elapsed() < 600) {
                    QCoreApplication::processEvents(QEventLoop::AllEvents, 5);
                }
                const QImage image = window.grabWindow();
                REQUIRE_FALSE(image.isNull());
                const QString name =
                    QStringLiteral("%1-%2-%3.png")
                        .arg(QString::fromLatin1(type),
                             marks ? QStringLiteral("on") : QStringLiteral("off"),
                             counts ? QStringLiteral("counts") : QStringLiteral("seen"));
                REQUIRE(image.save(QDir(out).filePath(name)));
                window.hide();
            }
        }
    }
}
