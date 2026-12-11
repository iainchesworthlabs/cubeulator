// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
// The situations to practise each lesson on. Each is made by turning a solved
// cube the opposite way to the way the lesson would put it right, and is kept
// only if following the lesson's own steps does put it right: so every drill can
// be done with what has been taught, and leaves the cube solved for the next.
#include <cube/teach/teach.hpp>

#include "model.hpp"

#include <algorithm>
#include <array>
#include <cstddef>
#include <mutex>
#include <random>
#include <span>
#include <utility>
#include <vector>

namespace cube::teach {

namespace {

using detail::Face;
using detail::kSides;
using detail::Move;
using detail::NCube;
using Moves = std::vector<Move>;

// Longer than any drill takes to follow.
constexpr int kMostSteps = 40;

[[nodiscard]] Moves operator+(Moves first, const Moves& then) {
    first.insert(first.end(), then.begin(), then.end());
    return first;
}

[[nodiscard]] Moves top(int quarters) {
    if (quarters == 0) {
        return {};
    }
    return {Move{.face = Face::U, .turns = quarters}};
}

// Turns of one side that come together, said as one, or as none.
[[nodiscard]] Moves joined(const Moves& moves) {
    Moves out;
    for (const Move move : moves) {
        if (out.empty() || out.back().face != move.face) {
            out.push_back(move);
            continue;
        }
        const int turns = (out.back().turns + move.turns) % 4;
        out.pop_back();
        if (turns != 0) {
            out.push_back({.face = move.face, .turns = turns});
        }
    }
    return out;
}

[[nodiscard]] Moves undo(Pattern pattern, Face front, int times = 1) {
    return detail::undo_pattern_moves(pattern, front, times);
}

[[nodiscard]] Moves redo(Pattern pattern, Face front, int times = 1) {
    return detail::pattern_moves(pattern, front, times);
}

// Every way of undoing `pattern` once, with any of `fronts` in front, and then
// turning the top any way.
[[nodiscard]] std::vector<Moves> blocks(Pattern pattern, std::span<const Face> fronts) {
    std::vector<Moves> all;
    for (const Face front : fronts) {
        for (int quarters = 0; quarters < 4; ++quarters) {
            all.push_back(undo(pattern, front) + top(quarters));
        }
    }
    return all;
}

// Any turn of the top, then one to `most` of those blocks.
[[nodiscard]] std::vector<Moves> runs(const std::vector<Moves>& blocks_of, int most) {
    std::vector<Moves> all;
    std::vector<Moves> longest{top(0), top(1), top(2), top(3)};
    for (int length = 1; length <= most; ++length) {
        std::vector<Moves> longer;
        for (const Moves& so_far : longest) {
            for (const Moves& block : blocks_of) {
                longer.push_back(so_far + block);
            }
        }
        all.insert(all.end(), longer.begin(), longer.end());
        longest = std::move(longer);
    }
    return all;
}

// One white edge knocked out of place: one, two or three turns.
[[nodiscard]] std::vector<Moves> daisy_setups() {
    Moves alphabet;
    for (const Face face : {Face::U, Face::F, Face::R, Face::B, Face::L}) {
        alphabet.push_back({.face = face, .turns = 1});
        alphabet.push_back({.face = face, .turns = 3});
    }
    std::vector<Moves> all;
    for (const Move a : alphabet) {
        all.push_back({a});
        for (const Move b : alphabet) {
            all.push_back({a, b});
            for (const Move c : alphabet) {
                all.push_back({a, b, c});
            }
        }
    }
    return all;
}

// One petal up, somewhere on top.
[[nodiscard]] std::vector<Moves> cross_setups() {
    std::vector<Moves> all;
    for (const Face side : kSides) {
        for (int quarters = 0; quarters < 4; ++quarters) {
            all.push_back(Moves{Move{.face = side, .turns = 2}} + top(quarters));
        }
    }
    return all;
}

// One corner out: waiting on top, or stuck underneath so that it has to come up
// first.
[[nodiscard]] std::vector<Moves> corner_setups() {
    std::vector<Moves> all;
    for (const Face front : kSides) {
        for (int quarters = 0; quarters < 4; ++quarters) {
            // Five Lifts are undone by one more, six being none.
            for (const Moves& lifts : {
                     undo(Pattern::Lift, front, 1),
                     undo(Pattern::Lift, front, 3),
                     redo(Pattern::Lift, front, 1),
                 }) {
                all.push_back(lifts + top(quarters));
                all.push_back(lifts + top(quarters) + undo(Pattern::Lift, front));
            }
        }
    }
    return all;
}

// One middle edge out: waiting on top, or stuck in the middle.
[[nodiscard]] std::vector<Moves> middle_setups() {
    std::vector<Moves> all;
    for (const Face front : kSides) {
        for (const Pattern slide : {Pattern::SlideRight, Pattern::SlideLeft}) {
            for (int quarters = 0; quarters < 4; ++quarters) {
                const Moves waiting = undo(slide, front) + top(quarters);
                all.push_back(waiting);
                for (const Face stuck : kSides) {
                    all.push_back(waiting + undo(Pattern::SlideRight, stuck));
                }
            }
        }
    }
    return all;
}

// Two top corners twisted, and nothing else.
[[nodiscard]] std::vector<Moves> twist_setups() {
    const Moves two = redo(Pattern::Twist, Face::F, 2);
    const Moves two_back = undo(Pattern::Twist, Face::F, 2);
    std::vector<Moves> all;
    for (int before = 0; before < 4; ++before) {
        for (int between = 1; between < 4; ++between) {
            for (int after = 0; after < 4; ++after) {
                all.push_back(top(before) + two + top(between) + two_back + top(after));
                all.push_back(top(before) + two_back + top(between) + two + top(after));
            }
        }
    }
    return all;
}

[[nodiscard]] std::vector<Moves> setups_for(LessonId lesson) {
    constexpr std::array kGreen{Face::F};
    switch (lesson) {
        case LessonId::Daisy:
            return daisy_setups();
        case LessonId::WhiteCross:
            return cross_setups();
        case LessonId::WhiteCorners:
        case LessonId::WhiteSide2:
            return corner_setups();
        case LessonId::MiddleLayer:
            return middle_setups();
        case LessonId::YellowCross:
            return runs(blocks(Pattern::Door, kGreen), 3);
        case LessonId::MatchEdges:
            return runs(blocks(Pattern::Fish, kSides), 2);
        case LessonId::PlaceCorners3:
        case LessonId::PlaceCorners2:
            return runs(blocks(Pattern::Chase, kSides), 2);
        case LessonId::TwistCorners3:
        case LessonId::TwistCorners2:
            return twist_setups();
        case LessonId::Meet3:
        case LessonId::Meet2:
            break;
    }
    return {};
}

// How many pieces a drill is out by, where it is one situation and no more; 0
// where the lesson's case decides.
[[nodiscard]] int pieces_out(LessonId lesson) {
    switch (lesson) {
        case LessonId::Daisy:
        case LessonId::WhiteCross:
        case LessonId::WhiteCorners:
        case LessonId::MiddleLayer:
        case LessonId::WhiteSide2:
            return 1;
        case LessonId::TwistCorners3:
        case LessonId::TwistCorners2:
            return 2;
        case LessonId::Meet3:
        case LessonId::YellowCross:
        case LessonId::MatchEdges:
        case LessonId::PlaceCorners3:
        case LessonId::Meet2:
        case LessonId::PlaceCorners2:
            break;
    }
    return 0;
}

// Follows the lesson's steps until it has no more.
[[nodiscard]] bool follow(NCube& cube, LessonId lesson) {
    for (int i = 0; i < kMostSteps; ++i) {
        const Result<Step> step = next_step(cube, lesson);
        if (!step) {
            return false;
        }
        if (step->turns.empty()) {
            return true;
        }
        detail::turn_by(cube, step->turns);
    }
    return false;
}

[[nodiscard]] bool makes_a_drill(const NCube& start, LessonId lesson, const NCube& solved) {
    const Result<Report> report = check(start, lesson);
    if (!report || report->verdict != Report::Verdict::Nearly) {
        return false;
    }
    // Every earlier lesson made, as it stands: the Twist forgives a top that has
    // been spun, and a drill should not begin with one. A drill's lesson has one
    // before it, a "Meet" lesson having no drills.
    const auto before = static_cast<LessonId>(static_cast<std::uint8_t>(lesson) - 1U);
    const Result<Report> earlier = check(start, before);
    if (!earlier || earlier->verdict != Report::Verdict::Done) {
        return false;
    }
    if (pieces_out(lesson) != 0 && report->pieces_left != pieces_out(lesson)) {
        return false;
    }
    NCube cube = start;
    if (!follow(cube, lesson)) {
        return false;
    }
    // A solved cube has no daisy: dropping its petals is what solves it again.
    if (lesson == LessonId::Daisy && !follow(cube, LessonId::WhiteCross)) {
        return false;
    }
    return cube == solved;
}

[[nodiscard]] std::vector<Drill> drills_for(LessonId lesson) {
    const NCube solved = NCube::solved(cube_size(course_of(lesson))).value();
    std::vector<Drill> drills;
    for (const Moves& candidate : setups_for(lesson)) {
        Moves setup = joined(candidate);
        NCube start = detail::turned(solved, setup);
        const auto same = std::ranges::find(drills, start, &Drill::start);
        if (same != drills.end()) {
            // The same cube by fewer turns.
            if (setup.size() < same->setup_from_solved.size()) {
                same->setup_from_solved = std::move(setup);
            }
        } else if (makes_a_drill(start, lesson, solved)) {
            drills.push_back({.start = std::move(start), .setup_from_solved = std::move(setup)});
        }
    }
    // Shuffled, the same way everywhere, so that one drill is not much like the
    // next.
    std::mt19937 rng{static_cast<std::uint32_t>(lesson) + 1U};
    for (std::size_t left = drills.size(); left > 1; --left) {
        std::swap(drills.at(left - 1), drills.at(rng() % left));
    }
    return drills;
}

// A lesson's drills are worked out the first time one is asked for.
[[nodiscard]] const std::vector<Drill>& drills_of(LessonId lesson) {
    static std::array<std::once_flag, kLessonCount> built;
    static std::array<std::vector<Drill>, kLessonCount> drills;
    const auto i = static_cast<std::size_t>(lesson);
    std::call_once(built.at(i), [i, lesson] { drills.at(i) = drills_for(lesson); });
    return drills.at(i);
}

}  // namespace

Result<Drill> make_drill(LessonId lesson, std::uint32_t seed) {
    const std::vector<Drill>& drills = drills_of(lesson);
    if (drills.empty()) {
        return std::unexpected(CubeError::no_solution);
    }
    return drills.at(seed % drills.size());
}

}  // namespace cube::teach
