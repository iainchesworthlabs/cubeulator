// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
#include "learn/drill/lesson_drill.hpp"

#include "controllers/direct_scan.hpp"
#include "controllers/held_cube.hpp"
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
#include <utility>

namespace cube::app {

namespace {

using cube::nxn::NCube;
using cube::solver::Face;
using cube::solver::Hold;
using cube::solver::Move;
using cube::solver::Place;
using cube::teach::CourseId;
using cube::teach::LessonId;
using cube::teach::Report;

// Longer than any walk: a bound, so that a fault could not go on for ever.
constexpr std::size_t kMostSteps = 120;

[[nodiscard]] bool is_lesson(int number) noexcept {
    return number >= 0 && number < static_cast<int>(cube::teach::kLessonCount);
}

[[nodiscard]] bool is_meeting(LessonId lesson) noexcept {
    return lesson == LessonId::Meet3 || lesson == LessonId::Meet2;
}

[[nodiscard]] bool is_twist(LessonId lesson) noexcept {
    return lesson == LessonId::TwistCorners3 || lesson == LessonId::TwistCorners2;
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

// `cube` turned as a whole so that hold.up is on top and hold.front in front,
// which is how it is drawn.
[[nodiscard]] NCube as_seen(NCube cube, const Hold& hold) {
    const cube::nxn::Geometry& geometry = cube.geometry();
    for (std::size_t rotation = 0; rotation < geometry.rotations().size(); ++rotation) {
        const cube::nxn::Permutation& p = geometry.rotation_permutation(rotation);
        if (geometry.face_of(p.at(geometry.index(Face::U, 0, 0))) == hold.up &&
            geometry.face_of(p.at(geometry.index(Face::F, 0, 0))) == hold.front) {
            cube.apply(p);
            break;
        }
    }
    return cube;
}

[[nodiscard]] bool same_size(const std::optional<NCube>& cube, int size) {
    return cube.has_value() && cube->size() == size;
}

}  // namespace

LessonDrill::LessonDrill(const LessonParts& parts, QObject* parent)
    : QObject(parent), parts_(parts), seed_(QRandomGenerator::global()->generate()) {
    connect(&parts_.camera, &LessonCamera::cubeChanged, this, &LessonDrill::cameraCubeChanged);
    connect(&parts_.camera, &LessonCamera::cubeScanned, this, &LessonDrill::cubeScanned);
    connect(&parts_.scan, &DirectScan::runningChanged, this, &LessonDrill::cameraChanged);
    // The camera saw the turn asked for.
    connect(&parts_.held, &HeldCube::moveSeen, this, [this]() {
        if (stage_ == Turns && following_) {
            next();
        }
    });
}

bool LessonDrill::canUseOwnCube() const noexcept {
    return !is_twist(lesson_);
}

bool LessonDrill::watchWanted() const noexcept {
    if (!colours_fresh_ || camera_refused_ || on_screen_) {
        return false;
    }
    switch (stage_) {
        case GetReady:
        case Turns:
        case Try:
        case Solved:
        case Offer:
            return true;
        case Closed:
        case Choose:
        case WarmUp:
        case Ready:
        case Scanning:
            break;
    }
    return false;
}

int LessonDrill::cubeSize() const noexcept {
    return cube::teach::cube_size(cube::teach::course_of(lesson_));
}

QString LessonDrill::said(const Move& move) const {
    return face_letter(as_held(hold_, move.face)) + QString::number(move.turns);
}

QString LessonDrill::topColour() const {
    const std::optional<NCube> now = shownCube();
    if (!now || now->size() != 3) {
        return {};
    }
    return colour_name(now->facelet(now->geometry().face_centre(hold_.up)));
}

QString LessonDrill::frontColour() const {
    const std::optional<NCube> now = shownCube();
    if (!now || now->size() != 3) {
        return {};
    }
    return colour_name(now->facelet(now->geometry().face_centre(hold_.front)));
}

QString LessonDrill::holdUp() const {
    return face_letter(hold_.up);
}

QString LessonDrill::holdFront() const {
    return face_letter(hold_.front);
}

std::optional<NCube> LessonDrill::shownCube() const {
    switch (stage_) {
        case GetReady: {
            const auto solved = NCube::solved(cubeSize());
            return solved ? std::optional<NCube>(*solved) : std::nullopt;
        }
        case Turns:
            return turns_.cube();
        case Try:
            return try_cube_;
        case Solved:
        case Ready:
            return end_cube_;
        case Closed:
        case Choose:
        case Offer:
        case WarmUp:
        case Scanning:
            break;
    }
    return std::nullopt;
}

std::optional<Move> LessonDrill::asked() const {
    return stage_ == Turns ? turns_.asked() : std::nullopt;
}

QString LessonDrill::turn() const {
    const std::optional<Move> move = asked();
    return move ? said(*move) : QString();
}

bool LessonDrill::canGoBack() const noexcept {
    if (stage_ == Turns) {
        return turns_.canGoBack() || !past_.empty();
    }
    return stage_ == Try && on_screen_ && !tries_.empty();
}

QString LessonDrill::backTurn() const {
    if (!on_screen_) {
        return {};
    }
    if (stage_ == Try && !tries_.empty()) {
        return said({.face = tries_.back().face, .turns = 4 - tries_.back().turns});
    }
    // A turn half made, or one not asked for, is just taken off.
    if (stage_ == Turns && !turns_.offTrack() && !turns_.halfDone() && turns_.made() > 0) {
        const Move& last = turns_.turns().at(turns_.made() - 1);
        return said({.face = last.face, .turns = 4 - last.turns});
    }
    return {};
}

QVariantMap LessonDrill::cube() const {
    const std::optional<NCube> now = shownCube();
    if (!now) {
        return {};
    }
    const NCube held = as_seen(*now, hold_);
    QVariantMap colours;
    for (const Face face : cube::solver::kAllFaces) {
        QVariantList names;
        for (const cube::solver::Color colour : cube::nxn::outside_view(held, face)) {
            names.append(colour_name(colour));
        }
        colours.insert(face_letter(face), names);
    }

    // From above, the front and the right, unless the turn asked for is on a
    // side that cannot be seen well from there.
    double pitch = 28;
    double yaw = -32;
    if (const std::optional<Move> move = asked()) {
        switch (as_held(hold_, move->face)) {
            case Face::L:
                yaw = 32;
                break;
            case Face::B:
                pitch = 24;
                yaw = -140;
                break;
            case Face::D:
                pitch = -30;
                break;
            case Face::U:
            case Face::R:
            case Face::F:
                break;
        }
    }
    return {
        {QStringLiteral("size"), held.size()},
        {QStringLiteral("colours"), colours},
        {QStringLiteral("pitch"), pitch},
        {QStringLiteral("yaw"), yaw},
    };
}

int LessonDrill::needed() const {
    if (!coming_back_ || !same_size(known_, cubeSize())) {
        return -1;
    }
    const auto report = cube::teach::check(*known_, lesson_);
    if (!report || report->verdict != Report::Verdict::EarlierBroken) {
        return -1;
    }
    return static_cast<int>(report->first_undone);
}

int LessonDrill::skill() const noexcept {
    return skill_index_ < skills_.size() ? static_cast<int>(skills_.at(skill_index_)) : -1;
}

void LessonDrill::setStage(Stage stage) {
    stage_ = stage;
    if (stage != Turns) {
        following_ = false;
    }
    emit changed();
    emit cubeChanged();
}

void LessonDrill::clearTurns() {
    turns_.clear();
    past_.clear();
    before_ = 0;
    total_ = 0;
}

void LessonDrill::reset() {
    clearTurns();
    drill_.reset();
    try_cube_.reset();
    tries_.clear();
    end_cube_.reset();
    known_.reset();
    skills_.clear();
    skill_index_ = 0;
    hold_ = cube::solver::kStatedHold;
    new_hold_ = false;
    on_screen_ = false;
    following_ = false;
    camera_refused_ = false;
    unreadable_ = false;
    sure_ = false;
    purpose_ = SetUp;
}

void LessonDrill::handBackCube() {
    // Nothing to put right where the lessons have forgotten the cube already:
    // the learner has left Learn.
    if (!std::exchange(turned_own_, false) || !parts_.camera.hasCube()) {
        return;
    }
    const std::optional<NCube> now = known_;
    parts_.camera.keepCube(now);
}

void LessonDrill::panelGone(int visit) {
    if (visit != visit_ || stage_ == Closed) {
        return;
    }
    handBackCube();
    reset();
    setStage(Closed);
}

bool LessonDrill::isOpen(int lesson, bool comingBack) const noexcept {
    return stage_ != Closed && lesson == static_cast<int>(lesson_) && comingBack == coming_back_;
}

void LessonDrill::open(int lesson, bool comingBack) {
    if (!is_lesson(lesson) || is_meeting(static_cast<LessonId>(lesson)) ||
        isOpen(lesson, comingBack)) {
        return;
    }
    // Coming back may be handing over to practice, part way through.
    handBackCube();
    reset();
    lesson_ = static_cast<LessonId>(lesson);
    step_lesson_ = lesson_;
    goal_ = lesson_;
    coming_back_ = comingBack;
    const bool screen = std::exchange(want_screen_, false);
    if (same_size(parts_.camera.cube(), cubeSize())) {
        known_ = parts_.camera.cube();
    }
    if (coming_back_) {
        setStage(Offer);
    } else if (screen || !canUseOwnCube()) {
        startScreen();
    } else {
        setStage(Choose);
    }
}

bool LessonDrill::newDrill() {
    auto drill = cube::teach::make_drill(lesson_, seed_++);
    if (!drill) {
        return false;
    }
    drill_ = *std::move(drill);
    return true;
}

void LessonDrill::startScreen() {
    on_screen_ = true;
    camera_refused_ = false;
    if (newDrill()) {
        beginTry();
    }
}

void LessonDrill::beginTry() {
    const auto step = cube::teach::next_step(drill_->start, lesson_);
    const Hold hold = step ? Hold{.up = step->up, .front = step->front} : cube::solver::kStatedHold;
    // On their own cube, held as it was while setting up: say so if it has to be
    // turned round for the try.
    new_hold_ = !on_screen_ && !(hold == hold_);
    hold_ = hold;
    step_lesson_ = lesson_;
    clearTurns();
    try_cube_ = drill_->start;
    tries_.clear();
    sure_ = false;
    setStage(Try);
}

void LessonDrill::useScreenCube() {
    if (stage_ == Closed || coming_back_) {
        return;
    }
    startScreen();
}

void LessonDrill::useOwnCube() {
    if (stage_ == Closed || coming_back_ || !canUseOwnCube()) {
        return;
    }
    on_screen_ = false;
    hold_ = cube::solver::kStatedHold;
    new_hold_ = false;
    setStage(GetReady);
}

void LessonDrill::cubeIsSolved() {
    if ((stage_ != GetReady && stage_ != Solved) || on_screen_ || coming_back_ || !newDrill()) {
        return;
    }
    purpose_ = SetUp;
    goal_ = lesson_;
    step_lesson_ = lesson_;
    hold_ = cube::solver::kStatedHold;
    new_hold_ = false;
    clearTurns();
    total_ = static_cast<int>(drill_->setup_from_solved.size());
    const auto solved = NCube::solved(cubeSize());
    if (solved) {
        takeTurns(*solved, drill_->setup_from_solved);
    }
}

void LessonDrill::helpMeSolve() {
    if ((stage_ != GetReady && stage_ != Solved) || on_screen_ || coming_back_) {
        return;
    }
    purpose_ = SolveIt;
    // The course's last lesson makes a solved cube.
    goal_ = cube::teach::lessons_of(cube::teach::course_of(lesson_)).back();
    known_.reset();
    startScan();
}

void LessonDrill::startScan() {
    camera_refused_ = false;
    unreadable_ = false;
    clearTurns();
    setStage(Scanning);
}

void LessonDrill::lookAgain() {
    if (stage_ != Scanning && stage_ != Turns) {
        return;
    }
    // Only a walk from a cube that was read can start again from another look.
    if (stage_ == Turns && (purpose_ == SetUp || purpose_ == ShowMe)) {
        return;
    }
    known_.reset();
    startScan();
}

void LessonDrill::refuseCamera() {
    camera_refused_ = true;
    following_ = false;
    emit changed();
}

void LessonDrill::cameraCubeChanged() {
    const std::optional<NCube>& read = parts_.camera.cube();
    if (stage_ != Closed && same_size(read, cubeSize())) {
        known_ = read;
    } else {
        known_.reset();
    }
    if (stage_ == Offer) {
        emit changed();
    }
}

void LessonDrill::cameraChanged() {
    if (!colours_fresh_ || parts_.scan.running() || parts_.scan.watching()) {
        return;
    }
    colours_fresh_ = false;
    following_ = false;
    emit changed();
}

void LessonDrill::cubeScanned() {
    // The camera has just measured this cube's colours. It may be closed
    // already: Check my cube closes it as soon as it has its answer, which can
    // be before this is told.
    colours_fresh_ = parts_.camera.use() != LessonCamera::Off;
    const std::optional<NCube>& read = parts_.camera.cube();
    if (stage_ == Scanning && same_size(read, cubeSize())) {
        useCube(*read);
    }
}

void LessonDrill::useCube(const NCube& cube) {
    if (stage_ != Scanning || cube.size() != cubeSize()) {
        return;
    }
    if (!cube::teach::check(cube, goal_)) {
        unreadable_ = true;
        emit changed();
        return;
    }
    known_ = cube;
    turned_own_ = false;
    walk(purpose_, goal_, cube);
}

bool LessonDrill::isThere(const NCube& cube) const {
    const auto report = cube::teach::check(cube, goal_);
    if (!report) {
        return false;
    }
    // Taking them there stops where the lesson starts; everything else, where
    // the lesson it is towards is made.
    return purpose_ == TakeMeThere ? report->verdict != Report::Verdict::EarlierBroken
                                   : report->verdict == Report::Verdict::Done;
}

void LessonDrill::walk(Purpose purpose, LessonId goal, const NCube& from) {
    purpose_ = purpose;
    goal_ = goal;
    clearTurns();
    // How long it is, so that the learner can be told how far there is to go.
    // The engine gives the same steps for the same cube.
    NCube cube = from;
    for (std::size_t i = 0; i < kMostSteps && !isThere(cube); ++i) {
        const auto step = cube::teach::next_step(cube, goal_);
        if (!step || step->turns.empty()) {
            break;
        }
        total_ += static_cast<int>(step->turns.size());
        cube.apply(step->turns);
    }
    walkOn(from);
}

void LessonDrill::walkOn(const NCube& cube) {
    const auto step = cube::teach::next_step(cube, goal_);
    if (!step) {
        unreadable_ = true;
        clearTurns();
        setStage(Scanning);
        return;
    }
    if (isThere(cube) || step->turns.empty() || past_.size() >= kMostSteps) {
        arrived(cube);
        return;
    }
    // A piece has just been done: keep it, to go back over.
    const bool going_on = turns_.finished();
    if (going_on) {
        before_ += static_cast<int>(turns_.turns().size());
        past_.push_back(
            {.turns = turns_, .hold = hold_, .lesson = step_lesson_, .new_hold = new_hold_});
    }
    const Hold hold{.up = step->up, .front = step->front};
    new_hold_ = going_on && !(hold == hold_);
    hold_ = hold;
    step_lesson_ = step->lesson;
    takeTurns(cube, step->turns);
}

void LessonDrill::arrived(const NCube& cube) {
    end_cube_ = cube;
    clearTurns();
    switch (purpose_) {
        case ShowMe:
        case SolveIt:
            sure_ = true;
            setStage(Solved);
            break;
        case TakeMeThere:
            setStage(Ready);
            break;
        case WarmUpStep:
            nextSkill();
            break;
        case SetUp:
            beginTry();
            break;
    }
}

void LessonDrill::takeTurns(const NCube& from, std::vector<Move> turns) {
    turns_.begin(from, std::move(turns));
    if (turns_.finished()) {
        turnsMade();
        return;
    }
    follow();
    // follow() says whether the camera can; setStage tells the panel.
    stage_ = Turns;
    emit changed();
    emit cubeChanged();
}

void LessonDrill::follow() {
    following_ = false;
    if (on_screen_ || camera_refused_ || !colours_fresh_ || !turns_.start() ||
        !parts_.scan.colours().has_value() || parts_.scan.size() != cubeSize()) {
        return;
    }
    cube::nxn::Step step;
    step.stage = cubeSize() == 2 ? cube::nxn::Stage::Corners : cube::nxn::Stage::Core;
    for (const Move& move : turns_.turns()) {
        step.moves.push_back({.face = move.face, .depth = 0, .turns = move.turns});
    }
    cube::nxn::Solution solution;
    solution.steps.push_back(std::move(step));
    parts_.solve.resumeCube(*turns_.start(), *turns_.start(), SolveController::Beginner,
                            static_cast<int>(turns_.made()), solution);
    // A new solution starts from the usual hold; these turns are held as they
    // say.
    parts_.held.setHold(hold_);
    following_ = true;
}

void LessonDrill::noteOwnCube() {
    if (on_screen_) {
        return;
    }
    turned_own_ = true;
    // Walking, the cube is known as they turn it. Setting a practice up, or
    // doing one, it is whatever they make of it.
    if (purpose_ == SetUp || purpose_ == ShowMe) {
        known_.reset();
    } else {
        known_ = turns_.cube();
    }
}

void LessonDrill::turnsMade() {
    const std::optional<NCube> cube = turns_.cube();
    if (!cube) {
        return;
    }
    if (purpose_ == SetUp) {
        beginTry();
    } else {
        walkOn(*cube);
    }
}

void LessonDrill::next() {
    if (stage_ != Turns || turns_.finished()) {
        return;
    }
    const std::size_t before = turns_.made();
    turns_.next();
    noteOwnCube();
    if (following_ && turns_.made() > before) {
        // The camera looks for the turn after.
        parts_.solve.nextMove();
    }
    if (turns_.finished()) {
        turnsMade();
        return;
    }
    emit cubeChanged();
}

void LessonDrill::turned(const QString& side, int turns) {
    const std::optional<Face> face = side_called(hold_, side);
    if (!on_screen_ || !face || turns < 1 || turns > 3) {
        return;
    }
    const Move move{.face = *face, .turns = turns};
    if (stage_ == Turns) {
        turns_.turned(move);
        if (turns_.finished()) {
            turnsMade();
            return;
        }
        emit cubeChanged();
        return;
    }
    if (stage_ != Try || !try_cube_) {
        return;
    }
    try_cube_->apply(move);
    // Turning a side back takes the turn away again, so Undo has nothing to say
    // about it.
    if (!tries_.empty() && tries_.back().face == move.face) {
        const int together = (tries_.back().turns + move.turns) % 4;
        tries_.pop_back();
        if (together != 0) {
            tries_.push_back({.face = move.face, .turns = together});
        }
    } else {
        tries_.push_back(move);
    }
    const auto report = cube::teach::check(*try_cube_, lesson_);
    if (report && report->verdict == Report::Verdict::Done) {
        end_cube_ = try_cube_;
        sure_ = true;
        setStage(Solved);
        return;
    }
    emit cubeChanged();
}

void LessonDrill::back() {
    if (stage_ == Try) {
        if (!on_screen_ || !try_cube_ || tries_.empty()) {
            return;
        }
        try_cube_->apply(Move{.face = tries_.back().face, .turns = 4 - tries_.back().turns});
        tries_.pop_back();
        emit cubeChanged();
        return;
    }
    if (stage_ != Turns) {
        return;
    }
    if (!turns_.canGoBack()) {
        // Back over the last turn of the piece before.
        if (past_.empty()) {
            return;
        }
        const Piece piece = std::move(past_.back());
        past_.pop_back();
        turns_ = piece.turns;
        hold_ = piece.hold;
        step_lesson_ = piece.lesson;
        new_hold_ = piece.new_hold;
        before_ -= static_cast<int>(turns_.turns().size());
        turns_.back();
        noteOwnCube();
        follow();
        emit changed();
        emit cubeChanged();
        return;
    }
    const std::size_t before = turns_.made();
    turns_.back();
    noteOwnCube();
    if (following_ && turns_.made() < before) {
        parts_.solve.previousMove();
    }
    emit cubeChanged();
}

void LessonDrill::showMe() {
    if (stage_ != Try || !drill_) {
        return;
    }
    // From how the practice started, whatever has been tried since. A real cube
    // practising the daisy is taken on until the petals are down again, so that
    // it ends solved, ready for the next one.
    const LessonId goal =
        !on_screen_ && lesson_ == LessonId::Daisy ? LessonId::WhiteCross : lesson_;
    const NCube start = drill_->start;
    walk(ShowMe, goal, start);
}

void LessonDrill::didIt() {
    if (stage_ == Try && !on_screen_) {
        turned_own_ = true;
        known_.reset();
        // What they should be holding now.
        const auto solved = NCube::solved(cubeSize());
        if (solved) {
            end_cube_ = *solved;
        }
        hold_ = cube::solver::kStatedHold;
        sure_ = false;
        setStage(Solved);
    } else if (stage_ == WarmUp) {
        turned_own_ = true;
        known_.reset();
        end_cube_.reset();
        nextSkill();
    }
}

void LessonDrill::another() {
    if (on_screen_) {
        if ((stage_ == Try || stage_ == Solved) && newDrill()) {
            beginTry();
        }
    } else if (stage_ == Solved) {
        cubeIsSolved();
    }
}

void LessonDrill::warmUp() {
    if (stage_ != Offer) {
        return;
    }
    // From the first thing their cube needs, if the app knows it; otherwise from
    // the start. The cross is made from the daisy, so that comes with it.
    const int first = needed();
    const auto course = cube::teach::lessons_of(cube::teach::course_of(lesson_));
    LessonId from = first >= 0 ? static_cast<LessonId>(first) : course.front();
    if (from == LessonId::WhiteCross) {
        from = LessonId::Daisy;
    }
    skills_.clear();
    skill_index_ = 0;
    for (const LessonId each : course) {
        if (each >= from && each < lesson_ && !is_meeting(each)) {
            skills_.push_back(each);
        }
    }
    setStage(skills_.empty() ? Ready : WarmUp);
}

void LessonDrill::nextSkill() {
    ++skill_index_;
    setStage(skill_index_ < skills_.size() ? WarmUp : Ready);
}

void LessonDrill::takeMeThere() {
    if (stage_ != Offer) {
        return;
    }
    purpose_ = TakeMeThere;
    goal_ = lesson_;
    if (same_size(known_, cubeSize())) {
        const NCube from = *known_;
        walk(TakeMeThere, lesson_, from);
    } else {
        startScan();
    }
}

void LessonDrill::showSkill() {
    if (stage_ != WarmUp || skill() < 0) {
        return;
    }
    purpose_ = WarmUpStep;
    goal_ = static_cast<LessonId>(skill());
    if (same_size(known_, cubeSize())) {
        const NCube from = *known_;
        walk(WarmUpStep, goal_, from);
    } else {
        startScan();
    }
}

}  // namespace cube::app
