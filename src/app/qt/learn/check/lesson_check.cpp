// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
#include "learn/check/lesson_check.hpp"

#include "controllers/direct_scan.hpp"
#include "learn/common/lesson_camera.hpp"
#include "learn/path/learn_controller.hpp"

#include <cube/nxn/geometry.hpp>
#include <cube/solver/cube.hpp>

#include <QString>
#include <QStringList>
#include <QVariantList>

#include <algorithm>
#include <array>
#include <cmath>
#include <cstddef>
#include <numbers>
#include <span>
#include <utility>
#include <vector>

namespace cube::app {

namespace {

using cube::nxn::NCube;
using cube::solver::Color;
using cube::solver::Face;
using cube::teach::LessonId;
using cube::teach::Report;

// How long after the sides change they are looked at.
constexpr std::chrono::milliseconds kSettle{250};

[[nodiscard]] bool is_lesson(int number) noexcept {
    return number >= 0 && number < static_cast<int>(cube::teach::kLessonCount);
}

[[nodiscard]] QString name_of(Color colour) {
    switch (colour) {
        case Color::White:
            return QStringLiteral("White");
        case Color::Yellow:
            return QStringLiteral("Yellow");
        case Color::Green:
            return QStringLiteral("Green");
        case Color::Blue:
            return QStringLiteral("Blue");
        case Color::Orange:
            return QStringLiteral("Orange");
        case Color::Red:
            return QStringLiteral("Red");
    }
    return {};
}

[[nodiscard]] QString letter_of(Face face) {
    switch (face) {
        case Face::U:
            return QStringLiteral("U");
        case Face::D:
            return QStringLiteral("D");
        case Face::L:
            return QStringLiteral("L");
        case Face::R:
            return QStringLiteral("R");
        case Face::F:
            return QStringLiteral("F");
        case Face::B:
            return QStringLiteral("B");
    }
    return {};
}

// The facelet at (row, col) of `face` as someone looking at that side from
// outside sees it (cube::nxn::outside_view), which is how the 3D views are
// painted.
[[nodiscard]] std::size_t facelet_seen_at(const NCube& cube, Face face, int row, int col) {
    const int last = cube.size() - 1;
    if (face == Face::R || face == Face::B) {
        col = last - col;
    } else if (face == Face::D) {
        row = last - row;
    }
    return cube.geometry().index(face, row, col);
}

// Where a cube is looked at from, as Cube3DView.viewPitch and viewYaw.
struct Viewpoint {
    double pitch = 0;
    double yaw = 0;
};

// From where what a lesson makes shows, as the lesson screen looks at it: the
// white cross and the white side from underneath.
[[nodiscard]] Viewpoint usual_view(LessonId lesson) {
    switch (lesson) {
        case LessonId::Daisy:
        case LessonId::YellowCross:
            return {.pitch = 52, .yaw = -28};
        case LessonId::WhiteCross:
        case LessonId::WhiteCorners:
        case LessonId::WhiteSide2:
            return {.pitch = -44, .yaw = -32};
        case LessonId::MatchEdges:
        case LessonId::PlaceCorners3:
        case LessonId::PlaceCorners2:
            return {.pitch = 38, .yaw = -32};
        default:
            return {.pitch = 24, .yaw = -32};
    }
}

// How squarely a side faces someone looking from `from`: above 0 it is in view.
// The 3D views turn the cube by the yaw about its upright, then tip it by the
// pitch.
[[nodiscard]] double facing(Face face, Viewpoint from) {
    const double x = face == Face::R ? 1 : (face == Face::L ? -1 : 0);
    const double y = face == Face::U ? 1 : (face == Face::D ? -1 : 0);
    const double z = face == Face::F ? 1 : (face == Face::B ? -1 : 0);
    const double yaw = from.yaw * std::numbers::pi / 180;
    const double pitch = from.pitch * std::numbers::pi / 180;
    const double turned_z = (z * std::cos(yaw)) - (x * std::sin(yaw));
    return (y * std::sin(pitch)) + (turned_z * std::cos(pitch));
}

// The lesson's usual view if everything lit shows from it, and otherwise the
// view from a corner that shows the most of it.
[[nodiscard]] Viewpoint view_showing(const NCube& cube, std::span<const std::size_t> lit,
                                     Viewpoint usual) {
    // A side seen more edge-on than this is not really shown.
    constexpr double kInView = 0.25;
    constexpr std::array<Viewpoint, 8> kFromCorners = {{{.pitch = 28, .yaw = -32},
                                                        {.pitch = 28, .yaw = 32},
                                                        {.pitch = -40, .yaw = -32},
                                                        {.pitch = -40, .yaw = 32},
                                                        {.pitch = 28, .yaw = -148},
                                                        {.pitch = 28, .yaw = 148},
                                                        {.pitch = -40, .yaw = -148},
                                                        {.pitch = -40, .yaw = 148}}};
    const auto shown = [&](Viewpoint from) {
        std::pair<std::size_t, double> score{0, 0.0};
        for (const std::size_t facelet : lit) {
            if (const double square = facing(cube.geometry().face_of(facelet), from);
                square > kInView) {
                ++score.first;
                score.second += square;
            }
        }
        return score;
    };
    if (shown(usual).first == lit.size()) {
        return usual;
    }
    Viewpoint best = usual;
    for (const Viewpoint from : kFromCorners) {
        if (shown(from) > shown(best)) {
            best = from;
        }
    }
    return best;
}

// What LessonCheck.picture says of a cube. `centres_help` leaves the centres of
// a 3x3 easy to see, to find one's way round by.
struct Picture {
    const NCube& cube;
    std::span<const std::size_t> lit;
    Viewpoint view;
    bool goal = false;
    bool centres_help = false;
    bool one_piece = false;
};

[[nodiscard]] QVariantMap painted(const Picture& picture) {
    const NCube& cube = picture.cube;
    const int size = cube.size();
    const int middle = size / 2;
    const bool has_centres = size % 2 == 1;

    QVariantMap colours;
    QVariantMap light;
    for (const Face face : cube::solver::kAllFaces) {
        QVariantList names;
        QVariantList levels;
        for (int row = 0; row < size; ++row) {
            for (int col = 0; col < size; ++col) {
                const std::size_t facelet = facelet_seen_at(cube, face, row, col);
                names.append(name_of(cube.facelet(facelet)));
                int level = 0;
                // With nothing in particular to light, the whole cube is.
                if (picture.lit.empty() ||
                    std::ranges::find(picture.lit, facelet) != picture.lit.end()) {
                    level = 2;
                } else if (picture.centres_help && has_centres && row == middle && col == middle) {
                    level = 1;
                }
                levels.append(level);
            }
        }
        colours.insert(letter_of(face), names);
        light.insert(letter_of(face), levels);
    }

    QStringList piece;
    if (picture.one_piece && (picture.lit.size() == 2 || picture.lit.size() == 3)) {
        std::vector<Color> stickers;
        for (const std::size_t facelet : picture.lit) {
            stickers.push_back(cube.facelet(facelet));
        }
        // In the order the colours are listed, so that white is said first.
        std::ranges::sort(stickers);
        for (const Color colour : stickers) {
            piece.append(name_of(colour));
        }
    }

    // The side facing whoever looks at the picture, which is the back when it
    // has been turned round to show what is lit.
    const Face towards = std::abs(picture.view.yaw) > 90 ? Face::B : Face::F;
    return {
        {QStringLiteral("size"), size},
        {QStringLiteral("colours"), colours},
        {QStringLiteral("light"), light},
        {QStringLiteral("pitch"), picture.view.pitch},
        {QStringLiteral("yaw"), picture.view.yaw},
        {QStringLiteral("front"),
         has_centres ? name_of(cube.at(towards, middle, middle)) : QString()},
        {QStringLiteral("piece"), piece},
        {QStringLiteral("marked"), !picture.lit.empty()},
        {QStringLiteral("goal"), picture.goal},
    };
}

}  // namespace

LessonCheck::LessonCheck(const LessonParts& parts, QObject* parent)
    : QObject(parent), parts_(parts) {
    waiting_.setSingleShot(true);
    settling_.setSingleShot(true);
    settling_.setInterval(kSettle);
    connect(&parts_.scan, &DirectScan::sidesChanged, this, &LessonCheck::sidesChanged);
    // Looked at once the scanner has finished what it is doing: while a camera
    // is being opened it says so before it has forgotten the last one's error.
    connect(&parts_.scan, &DirectScan::runningChanged, this, &LessonCheck::cameraChanged,
            Qt::QueuedConnection);
    connect(&parts_.camera, &LessonCamera::cubeScanned, this, &LessonCheck::scanned);
    connect(&settling_, &QTimer::timeout, this, &LessonCheck::judgeCandidates);
    connect(&waiting_, &QTimer::timeout, this, [this]() {
        // Away in Settings, say, with the camera off: the panel starts the
        // check again when it is back.
        if (!looking()) {
            return;
        }
        const int sides = parts_.scan.sidesRead();
        if (sides == 0) {
            giveUp(NothingSeen);
        } else if (sides < 6) {
            giveUp(NotAllSides);
        } else if (!parts_.scan.ambiguous()) {
            giveUp(DoesNotAddUp);
        } else {
            giveUp(colours_look_alike(parts_.scan.candidates(), lesson_) ? ColoursAlike
                                                                         : CannotTell);
        }
    });
}

int LessonCheck::shortOf() const noexcept {
    return found_ && found_->short_of ? static_cast<int>(*found_->short_of) : -1;
}

int LessonCheck::piecesLeft() const noexcept {
    return found_ ? found_->pieces_left : 0;
}

bool LessonCheck::misplaced() const noexcept {
    return found_ && found_->misplaced;
}

bool LessonCheck::spinOnly() const noexcept {
    return found_ && found_->spin_only;
}

bool LessonCheck::turnedWholeCube() const noexcept {
    return found_ && found_->turned_whole_cube;
}

bool LessonCheck::cameLoose() const noexcept {
    // One or two pieces out is something that came loose. More, and the cube
    // never got there, or someone has had it since.
    return answer_ == EarlierBroke && piecesLeft() <= 2;
}

QVariantMap LessonCheck::picture() const {
    if (!found_ || !found_->held) {
        return goalPicture(shortOf() >= 0 ? shortOf() : lesson());
    }
    if (found_->verdict == Report::Verdict::Done) {
        return painted({.cube = *found_->held, .lit = found_->lit, .view = usual_view(lesson_)});
    }
    const LessonId short_of = found_->short_of.value_or(lesson_);
    return painted(
        {.cube = *found_->held,
         .lit = found_->lit,
         .view = view_showing(*found_->held, found_->lit, usual_view(short_of)),
         .centres_help = true,
         // The yellow cross lights a shape and the matching edges
         // light all that match: neither is one piece.
         .one_piece = short_of != LessonId::YellowCross && short_of != LessonId::MatchEdges});
}

QVariantMap LessonCheck::goalPicture(int lesson) {
    if (!is_lesson(lesson)) {
        return {};
    }
    const auto id = static_cast<LessonId>(lesson);
    const cube::teach::Goal goal = cube::teach::goal(id);
    return painted({.cube = goal.cube, .lit = goal.facelets, .view = usual_view(id), .goal = true});
}

void LessonCheck::forget() {
    if (answer_ == None) {
        return;
    }
    waiting_.stop();
    settling_.stop();
    found_.reset();
    answer_ = None;
    emit changed();
}

void LessonCheck::look(int lesson) {
    if (!is_lesson(lesson)) {
        return;
    }
    lesson_ = static_cast<LessonId>(lesson);
    answer_ = Looking;
    found_.reset();
    sides_ = 0;
    settling_.stop();
    waiting_.start(patience_.for_first_side);
    emit changed();
}

void LessonCheck::notAllowed() {
    giveUp(NotAllowed);
}

bool LessonCheck::looking() const {
    return answer_ == Looking && parts_.camera.use() == LessonCamera::Scan;
}

void LessonCheck::sidesChanged() {
    if (!looking()) {
        return;
    }
    const int sides = parts_.scan.sidesRead();
    if (sides > sides_) {
        waiting_.start(patience_.for_next_side);
    }
    sides_ = sides;
    if (parts_.scan.ambiguous() && !settling_.isActive()) {
        settling_.start();
    }
}

void LessonCheck::cameraChanged() {
    if (!looking() || parts_.scan.starting() || parts_.scan.running() ||
        parts_.scan.cameraError().isEmpty()) {
        return;
    }
    giveUp(parts_.scan.cameraErrorCode() == QStringLiteral("notFound") ? NoCamera : CameraFailed);
}

void LessonCheck::scanned() {
    const auto& cube = parts_.camera.cube();
    if (!looking() || !cube) {
        return;
    }
    if (auto found = examine(std::span(&*cube, 1), lesson_)) {
        answerWith(std::move(*found));
    } else {
        giveUp(DoesNotAddUp);
    }
}

void LessonCheck::judgeCandidates() {
    if (!looking() || !parts_.scan.ambiguous()) {
        return;
    }
    const std::vector<NCube> cubes = parts_.scan.candidates();
    if (auto found = examine(cubes, lesson_)) {
        parts_.camera.keepCube(found->seen);
        answerWith(std::move(*found));
    }
}

void LessonCheck::answerWith(CheckFinding finding) {
    waiting_.stop();
    settling_.stop();
    found_ = std::move(finding);
    switch (found_->verdict) {
        case Report::Verdict::Done:
            answer_ = Done;
            parts_.learn.tick(lesson());
            break;
        case Report::Verdict::Nearly:
            answer_ = Nearly;
            break;
        case Report::Verdict::EarlierBroken:
            answer_ = EarlierBroke;
            break;
    }
    emit changed();
}

void LessonCheck::giveUp(Why why) {
    if (answer_ != Looking) {
        return;
    }
    waiting_.stop();
    settling_.stop();
    found_.reset();
    why_ = why;
    answer_ = Unseen;
    emit changed();
}

}  // namespace cube::app
