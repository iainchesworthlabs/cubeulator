// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
#include "learn/help/lesson_help.hpp"

#include "controllers/direct_scan.hpp"
#include "controllers/held_cube.hpp"
#include "learn/check/check_finding.hpp"
#include "learn/common/lesson_camera.hpp"
#include "solve_controller.hpp"

#include "colour_name.hpp"

#include <cube/nxn/geometry.hpp>
#include <cube/nxn/outside_view.hpp>
#include <cube/nxn/solution.hpp>

#include <QRandomGenerator>
#include <QVariantList>

#include <algorithm>
#include <array>
#include <chrono>
#include <cmath>
#include <numbers>
#include <span>
#include <utility>

namespace cube::app {

namespace {

using cube::nxn::NCube;
using cube::solver::Color;
using cube::solver::Face;
using cube::solver::Hold;
using cube::solver::Move;
using cube::solver::Place;
using cube::teach::LessonId;
using cube::teach::Pattern;
using cube::teach::Report;
using cube::teach::Step;

// How many of an earlier lesson's pieces can be out and still be something that
// came loose, which help puts back as it goes. More than that and the cube never
// got there, or someone has had it since.
constexpr int kCameLoose = 2;

// How long after the sides change they are looked at.
constexpr std::chrono::milliseconds kSettle{250};

[[nodiscard]] bool is_lesson(int number) noexcept {
    return number >= 0 && number < static_cast<int>(cube::teach::kLessonCount);
}

[[nodiscard]] QString face_letter(Face face) {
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
    return QStringLiteral("U");
}

// A side as the learner holds the cube is named by the letter the side there
// would have if the cube were held U up and F in front.
constexpr std::array<std::pair<Face, Place>, 6> kHeldSides = {{{Face::U, Place::Top},
                                                               {Face::D, Place::Bottom},
                                                               {Face::L, Place::Left},
                                                               {Face::R, Place::Right},
                                                               {Face::F, Place::Front},
                                                               {Face::B, Place::Back}}};

[[nodiscard]] Face as_held(const Hold& hold, Face side) noexcept {
    const Place place = cube::solver::place_of(hold, side);
    for (const auto& [letter, at] : kHeldSides) {
        if (at == place) {
            return letter;
        }
    }
    return side;
}

// The side of the cube that the learner calls `letter`.
[[nodiscard]] std::optional<Face> side_called(const Hold& hold, const QString& letter) {
    for (const auto& [held, place] : kHeldSides) {
        if (face_letter(held) == letter) {
            return cube::solver::side_at(hold, place);
        }
    }
    return std::nullopt;
}

// The turn of the whole cube that brings hold.up to the top and hold.front to
// the front: the facelet at i afterwards is the one that was at p[i].
[[nodiscard]] const cube::nxn::Permutation& turned_to(const cube::nxn::Geometry& geometry,
                                                      const Hold& hold) {
    for (std::size_t rotation = 0; rotation < geometry.rotations().size(); ++rotation) {
        const cube::nxn::Permutation& p = geometry.rotation_permutation(rotation);
        if (geometry.face_of(p.at(geometry.index(Face::U, 0, 0))) == hold.up &&
            geometry.face_of(p.at(geometry.index(Face::F, 0, 0))) == hold.front) {
            return p;
        }
    }
    return geometry.rotation_permutation(0);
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

[[nodiscard]] QString pattern_name(const std::optional<Pattern>& pattern) {
    if (!pattern.has_value()) {
        return {};
    }
    switch (*pattern) {
        case Pattern::Lift:
            return QStringLiteral("lift");
        case Pattern::SlideRight:
            return QStringLiteral("slideRight");
        case Pattern::SlideLeft:
            return QStringLiteral("slideLeft");
        case Pattern::Door:
            return QStringLiteral("door");
        case Pattern::Fish:
            return QStringLiteral("fish");
        case Pattern::Chase:
            return QStringLiteral("chase");
        case Pattern::Twist:
            return QStringLiteral("twist");
    }
    return {};
}

[[nodiscard]] LessonHelp::Kind kind_of(const NCube& cube, const Step& step) {
    // The Twist's common slip, which the engine spots and gives the way back
    // from: the Twist, some number of times, held as the step says.
    if (step.turned_whole_cube) {
        return LessonHelp::WholeCube;
    }
    if (step.takes_out) {
        return LessonHelp::TakeOut;
    }
    const cube::nxn::Geometry& geometry = cube.geometry();
    // A corner is three stickers; more than that is several of them.
    const bool several = step.piece.size() > 3;
    switch (step.lesson) {
        case LessonId::MatchEdges:
            // Each edge is its top sticker, then its side one.
            if (step.piece.size() == 8) {
                return LessonHelp::AllMatch;
            }
            if (step.piece.size() == 4 &&
                geometry.face_of(step.piece.at(1)) ==
                    cube::solver::opposite(geometry.face_of(step.piece.at(3)))) {
                return LessonHelp::OppositePair;
            }
            break;
        case LessonId::PlaceCorners3:
        case LessonId::PlaceCorners2:
            if (step.piece.empty()) {
                return LessonHelp::NoneHome;
            }
            if (several) {
                return LessonHelp::AllHome;
            }
            break;
        case LessonId::TwistCorners3:
        case LessonId::TwistCorners2:
            if (!step.pattern.has_value() && !step.turns.empty()) {
                return several ? LessonHelp::FinishSpin : LessonHelp::NextTwisted;
            }
            break;
        default:
            break;
    }
    return LessonHelp::Usual;
}

// The pattern that follows a step that only lines something up.
[[nodiscard]] std::optional<Pattern> pattern_after(const NCube& cube, const Step& step,
                                                   LessonId lesson) {
    if (step.pattern.has_value() || step.turns.empty()) {
        return std::nullopt;
    }
    NCube then = cube;
    then.apply(step.turns);
    const auto next = cube::teach::next_step(then, lesson);
    if (!next || next->lesson != step.lesson) {
        return std::nullopt;
    }
    return next->pattern;
}

// The centres of a 3x3 that the piece in hand is to be matched with, to be lit
// along with it.
[[nodiscard]] std::vector<std::size_t> centres_for(const NCube& cube, const Step& step) {
    if (cube.size() != 3 || step.takes_out) {
        return {};
    }
    std::vector<Color> wanted;
    const auto piece_colours_but = [&](std::optional<Color> but) {
        for (const std::size_t facelet : step.piece) {
            if (!but || cube.facelet(facelet) != *but) {
                wanted.push_back(cube.facelet(facelet));
            }
        }
    };
    // (Not the daisy: a lit yellow centre looks like the piece to find.)
    switch (step.lesson) {
        case LessonId::WhiteCross:
        case LessonId::WhiteCorners:
            piece_colours_but(Color::White);
            break;
        case LessonId::MatchEdges:
            piece_colours_but(Color::Yellow);
            break;
        case LessonId::MiddleLayer:
        case LessonId::PlaceCorners3:
            piece_colours_but(std::nullopt);
            break;
        default:
            break;
    }
    std::vector<std::size_t> centres;
    for (const Face face : cube::solver::kAllFaces) {
        const std::size_t centre = cube.geometry().face_centre(face);
        if (std::ranges::find(wanted, cube.facelet(centre)) != wanted.end()) {
            centres.push_back(centre);
        }
    }
    return centres;
}

// Where a cube is looked at from, as Cube3DView.viewPitch and viewYaw.
struct Viewpoint {
    double pitch = 0;
    double yaw = 0;
};

// From above, the front and the right: where turns are shown from.
constexpr Viewpoint kUsualView{.pitch = 28, .yaw = -32};
// Round behind, for a turn of the side facing away.
constexpr Viewpoint kBackView{.pitch = 24, .yaw = -140};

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

// The usual view if all of the piece shows from it, and otherwise the view from
// a corner that shows the most of it. `held` are facelets as the cube is held.
[[nodiscard]] Viewpoint view_showing(const cube::nxn::Geometry& geometry,
                                     std::span<const std::size_t> held) {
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
        for (const std::size_t facelet : held) {
            if (const double square = facing(geometry.face_of(facelet), from); square > kInView) {
                ++score.first;
                score.second += square;
            }
        }
        return score;
    };
    if (shown(kUsualView).first == held.size()) {
        return kUsualView;
    }
    Viewpoint best = kUsualView;
    for (const Viewpoint from : kFromCorners) {
        if (shown(from) > shown(best)) {
            best = from;
        }
    }
    return best;
}

}  // namespace

LessonHelp::LessonHelp(const LessonParts& parts, QObject* parent)
    : QObject(parent), parts_(parts), seed_(QRandomGenerator::global()->generate()) {
    // A cube read, or forgotten, since help last had one: that one is not the
    // learner's any more.
    connect(&parts_.camera, &LessonCamera::cubeChanged, this, &LessonHelp::forgetCube);
    connect(&parts_.camera, &LessonCamera::cubeScanned, this, &LessonHelp::cubeScanned);
    connect(&parts_.scan, &DirectScan::runningChanged, this, &LessonHelp::cameraChanged);
    connect(&parts_.scan, &DirectScan::sidesChanged, this, &LessonHelp::sidesChanged);
    settling_.setSingleShot(true);
    settling_.setInterval(kSettle);
    connect(&settling_, &QTimer::timeout, this, &LessonHelp::judgeCandidates);
    waiting_.setSingleShot(true);
    connect(&waiting_, &QTimer::timeout, this, &LessonHelp::askAgainIfColoursAlike);
}

int LessonHelp::stepLesson() const noexcept {
    return static_cast<int>(hasStep() ? step_.lesson : lesson_);
}

bool LessonHelp::hasStep() const noexcept {
    return start_.has_value() && !step_.turns.empty();
}

bool LessonHelp::stepping() const noexcept {
    return stage_ == ShowMe && hasStep() && index_ < step_.turns.size();
}

int LessonHelp::cubeSize() const noexcept {
    return cube::teach::cube_size(cube::teach::course_of(lesson_));
}

QString LessonHelp::pattern() const {
    return hasStep() ? pattern_name(step_.pattern) : QString();
}

QString LessonHelp::patternAfter() const {
    return hasStep() ? pattern_name(after_) : QString();
}

QString LessonHelp::shape() const {
    if (!hasStep() || step_.lesson != LessonId::YellowCross) {
        return {};
    }
    // The yellow stickers on top: the centre, and any edges.
    if (step_.piece.size() < 3) {
        return QStringLiteral("yellowDot");
    }
    // Two edges across from each other make a line.
    const cube::nxn::Position a = start_->geometry().position(step_.piece.at(1));
    const cube::nxn::Position b = start_->geometry().position(step_.piece.at(2));
    const bool line = a.row + b.row == 2 && a.col + b.col == 2;
    return line ? QStringLiteral("yellowLine") : QStringLiteral("yellowL");
}

QString LessonHelp::topColour() const {
    if (!start_ || start_->size() != 3) {
        return {};
    }
    return colour_name(start_->facelet(start_->geometry().face_centre(hold_.up)));
}

QString LessonHelp::frontColour() const {
    if (!start_ || start_->size() != 3) {
        return {};
    }
    return colour_name(start_->facelet(start_->geometry().face_centre(hold_.front)));
}

QString LessonHelp::holdUp() const {
    return face_letter(hold_.up);
}

QString LessonHelp::holdFront() const {
    return face_letter(hold_.front);
}

bool LessonHelp::turnedRound() const noexcept {
    return turned_round_ && index_ == 0;
}

QString LessonHelp::said(const Move& move) const {
    return face_letter(as_held(hold_, move.face)) + QString::number(move.turns);
}

QStringList LessonHelp::turns() const {
    QStringList all;
    for (const Move& move : step_.turns) {
        all.append(said(move));
    }
    return all;
}

std::optional<Move> LessonHelp::asked() const {
    if (!strayed_.empty()) {
        return Move{.face = strayed_.back().face, .turns = 4 - strayed_.back().turns};
    }
    if (index_ >= step_.turns.size()) {
        return std::nullopt;
    }
    const Move wanted = step_.turns.at(index_);
    return Move{.face = wanted.face, .turns = (wanted.turns - partial_ + 4) % 4};
}

QString LessonHelp::turn() const {
    const auto move = asked();
    return move ? said(*move) : QString();
}

bool LessonHelp::halfDone() const noexcept {
    return strayed_.empty() && partial_ != 0;
}

bool LessonHelp::canGoBack() const noexcept {
    return !strayed_.empty() || partial_ != 0 || index_ > 0;
}

bool LessonHelp::canFollow() const {
    return !on_screen_ && colours_fresh_ && parts_.scan.colours().has_value() &&
           parts_.scan.size() == cubeSize();
}

std::optional<NCube> LessonHelp::shownCube() const {
    if (!start_) {
        return std::nullopt;
    }
    NCube cube = *start_;
    for (std::size_t i = 0; i < index_ && i < step_.turns.size(); ++i) {
        cube.apply(step_.turns.at(i));
    }
    if (partial_ != 0 && index_ < step_.turns.size()) {
        cube.apply(Move{.face = step_.turns.at(index_).face, .turns = partial_});
    }
    for (const Move& move : strayed_) {
        cube.apply(move);
    }
    return cube;
}

QVariantMap LessonHelp::cube() const {
    const std::optional<NCube> now = shownCube();
    if (!now) {
        return {};
    }
    const cube::nxn::Geometry& geometry = now->geometry();
    const cube::nxn::Permutation& held_from = turned_to(geometry, hold_);
    NCube held = *now;
    held.apply(held_from);

    // The first two layers light the piece, where there is one to light; the
    // turns, and a cube that is done, are shown in all their colours.
    const bool pointing =
        (stage_ == WhichPiece || stage_ == Idea) && hasStep() && !step_.piece.empty();
    std::vector<std::size_t> centres;
    if (pointing) {
        centres = centres_for(*start_, step_);
    }
    // The piece, and then the centres, in the numbers of the cube as held.
    std::vector<std::size_t> piece;

    const int size = held.size();
    const int middle = size / 2;
    QVariantMap colours;
    QVariantMap light;
    for (const Face face : cube::solver::kAllFaces) {
        QVariantList names;
        QVariantList levels;
        for (int row = 0; row < size; ++row) {
            for (int col = 0; col < size; ++col) {
                const std::size_t at = facelet_seen_at(held, face, row, col);
                const std::size_t own = held_from.at(at);
                names.append(colour_name(held.facelet(at)));
                int level = 2;
                if (pointing) {
                    if (std::ranges::find(step_.piece, own) != step_.piece.end()) {
                        piece.push_back(at);
                    } else if (std::ranges::find(centres, own) == centres.end()) {
                        level = size == 3 && row == middle && col == middle ? 1 : 0;
                    }
                }
                levels.append(level);
            }
        }
        colours.insert(face_letter(face), names);
        light.insert(face_letter(face), levels);
    }

    Viewpoint view = kUsualView;
    if (pointing) {
        view = view_showing(geometry, piece);
    } else if (stepping()) {
        if (const auto move = asked(); move && as_held(hold_, move->face) == Face::B) {
            view = kBackView;
        }
    }

    return {
        {QStringLiteral("size"), size},    {QStringLiteral("colours"), colours},
        {QStringLiteral("light"), light},  {QStringLiteral("pitch"), view.pitch},
        {QStringLiteral("yaw"), view.yaw},
    };
}

void LessonHelp::setStage(Stage stage) {
    stage_ = stage;
    if (stage_ != Scanning) {
        waiting_.stop();
    }
    emit changed();
    emit turnChanged();
}

void LessonHelp::panelGone(int visit) {
    if (visit != visit_ || stage_ == Closed) {
        return;
    }
    setStage(Closed);
}

void LessonHelp::open(int lesson) {
    if (!is_lesson(lesson)) {
        return;
    }
    const auto id = static_cast<LessonId>(lesson);
    if (stage_ != Closed && id == lesson_) {
        return;
    }
    lesson_ = id;
    on_screen_ = false;
    camera_refused_ = false;
    steps_done_ = 0;
    start_.reset();
    step_ = {};
    index_ = 0;
    partial_ = 0;
    strayed_.clear();
    kind_ = Usual;
    after_.reset();
    turned_round_ = false;

    const auto& scanned = parts_.camera.cube();
    if (left_ && left_->start.size() == cubeSize()) {
        if (left_->index > 0 && left_->lesson == lesson_) {
            // Part way through a step of this lesson: carry on with it. The
            // cube cannot be asked about until its turns are all made.
            const Left left = *left_;
            take(left.start, left.step);
            index_ = left.index;
            follow();
            setStage(ShowMe);
        } else {
            NCube cube = left_->start;
            for (std::size_t i = 0; i < left_->index; ++i) {
                cube.apply(left_->step.turns.at(i));
            }
            look(cube, true);
        }
    } else if (scanned && scanned->size() == cubeSize()) {
        look(*scanned, true);
    } else {
        setStage(NeedCube);
    }
    take_me_there_ = false;
}

void LessonHelp::takeMeThere() {
    if (stage_ == NotReady) {
        helpFromHere();
        return;
    }
    take_me_there_ = true;
}

void LessonHelp::scan() {
    if (stage_ == Closed) {
        return;
    }
    on_screen_ = false;
    camera_refused_ = false;
    start_.reset();
    step_ = {};
    index_ = 0;
    partial_ = 0;
    strayed_.clear();
    waiting_.stop();
    setStage(Scanning);
}

void LessonHelp::refuseCamera() {
    camera_refused_ = true;
    if (stage_ == Scanning) {
        setStage(NeedCube);
    } else {
        emit changed();
    }
}

void LessonHelp::useScreenCube() {
    if (stage_ == Closed) {
        return;
    }
    const auto drill = cube::teach::make_drill(lesson_, seed_++);
    if (!drill) {
        return;
    }
    on_screen_ = true;
    steps_done_ = 0;
    turned_round_ = false;
    look(drill->start, true);
}

void LessonHelp::helpFromHere() {
    if (stage_ == NotReady) {
        setStage(WhichPiece);
    }
}

void LessonHelp::handOverCube() {
    // A copy: the lessons' camera says the cube changed, and help forgets its own.
    if (const std::optional<NCube> cube = shownCube(); cube && !on_screen_) {
        parts_.camera.keepCube(cube);
    }
}

void LessonHelp::deeper() {
    if (stage_ == WhichPiece) {
        setStage(Idea);
    } else if (stage_ == Idea) {
        follow();
        setStage(ShowMe);
    }
}

void LessonHelp::look(const NCube& cube, bool first) {
    const auto report = cube::teach::check(cube, lesson_);
    const auto next = cube::teach::next_step(cube, lesson_);
    if (!report || !next) {
        start_.reset();
        step_ = {};
        index_ = 0;
        setStage(Unreadable);
        return;
    }
    take(cube, *next);
    keep();
    if (next->turns.empty()) {
        setStage(Done);
    } else if (first && !on_screen_ && !take_me_there_ &&
               report->verdict == Report::Verdict::EarlierBroken &&
               report->pieces_left > kCameLoose) {
        setStage(NotReady);
    } else if (first) {
        setStage(WhichPiece);
    } else {
        follow();
        setStage(ShowMe);
    }
}

void LessonHelp::take(const NCube& cube, const Step& step) {
    const Hold hold{.up = step.up, .front = step.front};
    turned_round_ = steps_done_ > 0 && !step.turns.empty() && !(hold == hold_);
    hold_ = hold;
    start_ = cube;
    step_ = step;
    index_ = 0;
    partial_ = 0;
    strayed_.clear();
    kind_ = kind_of(cube, step);
    after_ = pattern_after(cube, step, lesson_);
}

void LessonHelp::follow() {
    if (on_screen_ || !hasStep()) {
        return;
    }
    cube::nxn::Step turns;
    turns.stage = start_->size() == 2 ? cube::nxn::Stage::Corners : cube::nxn::Stage::Core;
    for (const Move& move : step_.turns) {
        turns.moves.push_back({.face = move.face, .depth = 0, .turns = move.turns});
    }
    cube::nxn::Solution solution;
    solution.steps.push_back(std::move(turns));
    parts_.solve.resumeCube(*start_, *start_, SolveController::Beginner, static_cast<int>(index_),
                            solution);
    // A new solution starts from the usual hold; this one is held as the step
    // says.
    parts_.held.setHold(hold_);
}

void LessonHelp::keep() {
    if (on_screen_ || !start_) {
        return;
    }
    left_ = Left{.start = *start_, .step = step_, .index = index_, .lesson = lesson_};
}

void LessonHelp::finishStep() {
    NCube cube = *start_;
    cube.apply(step_.turns);
    ++steps_done_;
    look(cube, false);
}

void LessonHelp::advance() {
    if (!stepping()) {
        return;
    }
    if (on_screen_) {
        if (const auto move = asked()) {
            turnMade(face_letter(as_held(hold_, move->face)), move->turns);
        }
        return;
    }
    ++index_;
    // The camera looks for the turn after.
    parts_.solve.nextMove();
    if (index_ == step_.turns.size()) {
        finishStep();
        return;
    }
    keep();
    emit turnChanged();
}

void LessonHelp::turnMade(const QString& side, int turns) {
    const std::optional<Face> face = side_called(hold_, side);
    if (!on_screen_ || !stepping() || !face || turns < 1 || turns > 3) {
        return;
    }
    const Move made{.face = *face, .turns = turns};
    const Move wanted = step_.turns.at(index_);
    // A turn that was not asked for, to be undone before anything else.
    const auto stray = [this](const Move& move) {
        if (!strayed_.empty() && strayed_.back().face == move.face) {
            const int together = (strayed_.back().turns + move.turns) % 4;
            if (together == 0) {
                strayed_.pop_back();
            } else {
                strayed_.back().turns = together;
            }
        } else {
            strayed_.push_back(move);
        }
    };
    if (!strayed_.empty() || made.face != wanted.face) {
        stray(made);
    } else {
        partial_ = (partial_ + made.turns) % 4;
        if (partial_ == wanted.turns) {
            partial_ = 0;
            ++index_;
            if (index_ == step_.turns.size()) {
                finishStep();
                return;
            }
        } else if (partial_ != 0 && wanted.turns != 2) {
            // The side asked for, the wrong way. (Half a half turn is on the
            // way, either way round.)
            stray({.face = made.face, .turns = std::exchange(partial_, 0)});
        }
    }
    emit turnChanged();
}

void LessonHelp::back() {
    if (stage_ != ShowMe) {
        return;
    }
    if (!strayed_.empty()) {
        strayed_.clear();
    } else if (partial_ != 0) {
        partial_ = 0;
    } else if (index_ > 0) {
        --index_;
        if (!on_screen_) {
            parts_.solve.previousMove();
            keep();
        }
    } else {
        return;
    }
    emit turnChanged();
}

void LessonHelp::forgetCube() {
    left_.reset();
}

void LessonHelp::cubeScanned() {
    // The camera is open and has just measured this cube's colours.
    colours_fresh_ = true;
    left_.reset();
    const auto& cube = parts_.camera.cube();
    if (stage_ == Scanning && cube && cube->size() == cubeSize()) {
        useCube(*cube);
    }
}

void LessonHelp::cameraChanged() {
    if (colours_fresh_ && !parts_.scan.running()) {
        colours_fresh_ = false;
        emit changed();
    }
}

void LessonHelp::sidesChanged() {
    if (stage_ != Scanning || !parts_.scan.ambiguous()) {
        return;
    }
    if (!settling_.isActive()) {
        settling_.start();
    }
    if (!waiting_.isActive()) {
        waiting_.start(patience_);
    }
}

void LessonHelp::askAgainIfColoursAlike() {
    if (stage_ == Scanning && parts_.scan.ambiguous() &&
        parts_.camera.use() == LessonCamera::Scan &&
        colours_look_alike(parts_.scan.candidates(), lesson_)) {
        setStage(ColoursAlike);
    }
}

void LessonHelp::judgeCandidates() {
    if (stage_ != Scanning || !parts_.scan.ambiguous() ||
        parts_.camera.use() != LessonCamera::Scan) {
        return;
    }
    // As Check my cube judges them: the one cube they are, if they differ only
    // in how it is held; or that every one of them has the lesson made.
    const std::vector<NCube> cubes = parts_.scan.candidates();
    const auto found = examine(cubes, lesson_);
    if (!found) {
        return;
    }
    if (found->seen) {
        parts_.camera.keepCube(found->seen);
        useCube(*found->seen);
    } else if (found->verdict == Report::Verdict::Done) {
        useCube(cubes.front());
        // Which of them it is stays unknown.
        left_.reset();
    }
}

void LessonHelp::useCube(const NCube& cube) {
    if (stage_ == Closed) {
        return;
    }
    on_screen_ = false;
    steps_done_ = 0;
    turned_round_ = false;
    look(cube, true);
}

}  // namespace cube::app
