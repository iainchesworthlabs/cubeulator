// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
#include "learner_cubes.hpp"

#include <cube/nxn/geometry.hpp>
#include <cube/solver/hold.hpp>
#include <cube/solver/notation.hpp>

#include <algorithm>
#include <array>
#include <random>
#include <span>
#include <utility>

namespace partial_check {

namespace {

using cube::nxn::NCube;
using cube::solver::Face;
using cube::solver::Hold;
using cube::solver::Move;
using cube::solver::Place;
using cube::teach::LessonId;
using cube::teach::Step;
using Moves = std::vector<Move>;
using Rng = std::mt19937;

// More steps than any lesson takes.
constexpr int kMostSteps = 80;

[[nodiscard]] std::size_t below(Rng& rng, std::size_t count) {
    return static_cast<std::size_t>(rng() % static_cast<std::uint32_t>(count));
}

[[nodiscard]] Move any_quarter_turn(Rng& rng) {
    const auto face = static_cast<Face>(below(rng, 6));
    return {.face = face, .turns = below(rng, 2) == 0 ? 1 : 3};
}

[[nodiscard]] NCube scramble(int size, Rng& rng) {
    if (size == 2) {
        return cube::nxn::random_scramble(
            {.size = 2, .seed = static_cast<unsigned>(rng()), .moves = 30});
    }
    NCube cube = NCube::solved(size).value();
    for (int i = 0; i < 30; ++i) {
        const auto face = static_cast<Face>(below(rng, 6));
        cube.apply(Move{.face = face, .turns = 1 + static_cast<int>(below(rng, 3))});
    }
    return cube;
}

struct Walk {
    // Each step, with the cube it was asked of.
    std::vector<std::pair<NCube, Step>> steps;
    NCube end;
};

[[nodiscard]] Walk follow(NCube cube, LessonId lesson) {
    std::vector<std::pair<NCube, Step>> steps;
    for (int i = 0; i < kMostSteps; ++i) {
        Step step = cube::teach::next_step(cube, lesson).value();
        if (step.turns.empty()) {
            break;
        }
        const Moves turns = step.turns;
        steps.emplace_back(cube, std::move(step));
        cube.apply(turns);
    }
    return {.steps = std::move(steps), .end = std::move(cube)};
}

// The side a quarter turn of the whole cube about `up` brings `face` to.
[[nodiscard]] Face next_round(Face up, Face face) {
    if (face == up || face == cube::solver::opposite(up)) {
        return face;
    }
    return cube::solver::side_at(Hold{.up = up, .front = face}, Place::Right);
}

// lessons.md, "The six patterns", with the cube held as `hold` says.
[[nodiscard]] Moves pattern_as_held(std::string_view written, const Hold& hold) {
    constexpr std::array kPlaces = {Place::Top,   Place::Bottom, Place::Left,
                                    Place::Right, Place::Front,  Place::Back};
    Moves moves = cube::solver::parse_algorithm(written).value();
    for (Move& move : moves) {
        move.face = cube::solver::side_at(hold, kPlaces.at(static_cast<std::size_t>(move.face)));
    }
    return moves;
}

// The patterns a learner has met by the time they are on `lesson`.
[[nodiscard]] std::vector<std::string_view> patterns_by(LessonId lesson) {
    constexpr std::string_view kLift = "R U R' U'";
    constexpr std::string_view kSlide = "U R U' R' U' F' U F";
    constexpr std::string_view kDoor = "F R U R' U' F'";
    constexpr std::string_view kFish = "R U R' U R U2 R' U";
    constexpr std::string_view kChase = "U R U' L' U R' U' L";
    constexpr std::string_view kTwist = "R' D' R D";
    switch (lesson) {
        case LessonId::Meet3:
        case LessonId::Daisy:
        case LessonId::WhiteCross:
        case LessonId::WhiteCorners:
        case LessonId::Meet2:
        case LessonId::WhiteSide2:
            return {kLift};
        case LessonId::MiddleLayer:
            return {kLift, kSlide};
        case LessonId::YellowCross:
            return {kLift, kSlide, kDoor};
        case LessonId::MatchEdges:
            return {kLift, kSlide, kDoor, kFish};
        case LessonId::PlaceCorners3:
            return {kLift, kSlide, kDoor, kFish, kChase};
        case LessonId::TwistCorners3:
            return {kLift, kSlide, kDoor, kFish, kChase, kTwist};
        case LessonId::PlaceCorners2:
            return {kLift, kChase};
        case LessonId::TwistCorners2:
            return {kLift, kChase, kTwist};
    }
    return {kLift};
}

// A step of the walk, preferring one of more than one turn: the one a slip can
// happen in.
[[nodiscard]] std::size_t a_step(const Walk& walk, Rng& rng) {
    std::vector<std::size_t> longer;
    for (std::size_t i = 0; i < walk.steps.size(); ++i) {
        if (walk.steps.at(i).second.turns.size() > 1) {
            longer.push_back(i);
        }
    }
    if (longer.empty()) {
        return below(rng, walk.steps.size());
    }
    return longer.at(below(rng, longer.size()));
}

// The step `at` made wrong, and every step after it made as it would have been:
// a learner working from memory does not see the slip.
[[nodiscard]] NCube slipped(const Walk& walk, std::size_t at, Mistake mistake, Rng& rng) {
    const auto& [before, step] = walk.steps.at(at);
    Moves turns = step.turns;
    const std::size_t which = below(rng, turns.size());
    const auto turn = turns.begin() + static_cast<std::ptrdiff_t>(which);
    switch (mistake) {
        case Mistake::skipped_turn:
            turns.erase(turn);
            break;
        case Mistake::wrong_way:
            turn->turns = turn->turns == 2 ? 1 : 4 - turn->turns;
            break;
        case Mistake::twice:
            turns.insert(turn, *turn);
            break;
        case Mistake::wrong_layer: {
            const Face meant = turn->face;
            while (turn->face == meant || turn->face == cube::solver::opposite(meant)) {
                turn->face = static_cast<Face>(below(rng, 6));
            }
            break;
        }
        case Mistake::wrong_front: {
            const std::size_t rounds = 1 + below(rng, 3);
            for (Move& move : turns) {
                for (std::size_t i = 0; i < rounds; ++i) {
                    move.face = next_round(step.up, move.face);
                }
            }
            break;
        }
        case Mistake::mirrored: {
            const Face right =
                cube::solver::side_at(Hold{.up = step.up, .front = step.front}, Place::Right);
            for (Move& move : turns) {
                if (move.face == right) {
                    move.face = cube::solver::opposite(right);
                } else if (move.face == cube::solver::opposite(right)) {
                    move.face = right;
                }
                move.turns = 4 - move.turns;
            }
            break;
        }
        case Mistake::not_lined_up:
            turns.insert(turns.begin(),
                         Move{.face = step.up, .turns = 1 + static_cast<int>(below(rng, 3))});
            break;
        case Mistake::none:
        case Mistake::stopped:
        case Mistake::mid_pattern:
        case Mistake::knocked:
        case Mistake::knocked_twice:
        case Mistake::extra:
        case Mistake::scrambled:
            break;
    }
    NCube cube = before;
    cube.apply(turns);
    for (std::size_t i = at + 1; i < walk.steps.size(); ++i) {
        cube.apply(walk.steps.at(i).second.turns);
    }
    return cube;
}

// Turned so that the side the lesson holds on top is U, and the one in front F.
// A 3x3 is left alone: its centres already say which side is which.
[[nodiscard]] NCube as_held(NCube cube, LessonId lesson) {
    if (cube.size() != 2) {
        return cube;
    }
    const Step step = cube::teach::next_step(cube, lesson).value();
    const cube::nxn::Geometry& geometry = cube.geometry();
    for (std::size_t rotation = 0; rotation < 24; ++rotation) {
        const cube::nxn::Permutation& permutation = geometry.rotation_permutation(rotation);
        if (geometry.face_of(permutation.at(geometry.index(Face::U, 0, 0))) == step.up &&
            geometry.face_of(permutation.at(geometry.index(Face::F, 0, 0))) == step.front) {
            cube.apply(permutation);
            return cube;
        }
    }
    return cube;
}

}  // namespace

std::string_view name_of(Mistake mistake) noexcept {
    switch (mistake) {
        case Mistake::none:
            return "finished";
        case Mistake::stopped:
            return "stopped part way";
        case Mistake::mid_pattern:
            return "stopped mid-pattern";
        case Mistake::skipped_turn:
            return "skipped a turn";
        case Mistake::wrong_way:
            return "a turn the wrong way";
        case Mistake::twice:
            return "a turn twice";
        case Mistake::wrong_layer:
            return "the wrong layer";
        case Mistake::wrong_front:
            return "held a side round";
        case Mistake::mirrored:
            return "other hand";
        case Mistake::not_lined_up:
            return "not lined up first";
        case Mistake::knocked:
            return "one layer knocked";
        case Mistake::knocked_twice:
            return "two layers knocked";
        case Mistake::extra:
            return "a pattern too many";
        case Mistake::scrambled:
            return "scrambled";
    }
    return "?";
}

std::vector<LearnerCube> learner_cubes(LessonId lesson, std::uint32_t seed) {
    Rng rng{(seed * 31U) + static_cast<std::uint32_t>(lesson)};
    const int size = cube::teach::cube_size(cube::teach::course_of(lesson));
    NCube start = scramble(size, rng);
    // Everything before this lesson done, as a learner on it would have.
    if (lesson != LessonId::Daisy && lesson != LessonId::WhiteSide2) {
        start = follow(start, static_cast<LessonId>(static_cast<std::uint8_t>(lesson) - 1U)).end;
    }
    const Walk walk = follow(start, lesson);

    std::vector<LearnerCube> cubes;
    const auto add = [&](const NCube& cube, Mistake mistake) {
        cubes.push_back({.cube = as_held(cube, lesson), .mistake = mistake});
    };
    add(walk.end, Mistake::none);
    if (!walk.steps.empty()) {
        add(walk.steps.at(below(rng, walk.steps.size())).first, Mistake::stopped);
        const auto& [before, step] = walk.steps.at(a_step(walk, rng));
        if (step.turns.size() > 1) {
            const std::size_t made = 1 + below(rng, step.turns.size() - 1);
            NCube part = before;
            part.apply(std::span<const Move>{step.turns}.first(made));
            add(part, Mistake::mid_pattern);
        }
        for (const Mistake mistake :
             {Mistake::skipped_turn, Mistake::wrong_way, Mistake::twice, Mistake::wrong_layer,
              Mistake::wrong_front, Mistake::mirrored, Mistake::not_lined_up}) {
            add(slipped(walk, a_step(walk, rng), mistake, rng), mistake);
        }
    }

    NCube knocked = walk.end;
    knocked.apply(any_quarter_turn(rng));
    add(knocked, Mistake::knocked);
    knocked.apply(any_quarter_turn(rng));
    add(knocked, Mistake::knocked_twice);

    const Step held = cube::teach::next_step(walk.end, lesson).value();
    const std::vector<std::string_view> patterns = patterns_by(lesson);
    Hold hold{.up = held.up, .front = held.front};
    for (std::size_t i = below(rng, 4); i > 0; --i) {
        hold.front = next_round(hold.up, hold.front);
    }
    NCube extra = walk.end;
    extra.apply(pattern_as_held(patterns.at(below(rng, patterns.size())), hold));
    add(extra, Mistake::extra);

    add(scramble(size, rng), Mistake::scrambled);
    return cubes;
}

}  // namespace partial_check
