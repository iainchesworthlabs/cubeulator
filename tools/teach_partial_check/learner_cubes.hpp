// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once

// Cubes someone learning might hold up when they press "Check my cube": made by
// following the teaching engine's own steps from a scramble, and then going
// wrong in the ways a beginner does.

#include <cube/nxn/cube.hpp>
#include <cube/teach/teach.hpp>

#include <cstddef>
#include <cstdint>
#include <string_view>
#include <vector>

namespace partial_check {

enum class Mistake : std::uint8_t {
    none,           // finished the lesson
    stopped,        // checked with some of it still to do
    mid_pattern,    // stopped in the middle of a pattern
    skipped_turn,   // one turn left out, then carried on from memory
    wrong_way,      // one turn made the other way
    twice,          // one turn made twice
    wrong_layer,    // one turn of the side next to the right one
    wrong_front,    // a whole step done with the cube held a side round
    mirrored,       // a whole step done with the other hand
    not_lined_up,   // a step done without spinning the top to the right place first
    knocked,        // finished, then one layer got turned
    knocked_twice,  // finished, then two
    extra,          // finished, then did a pattern once more
    scrambled,      // never did any of it
};
inline constexpr std::size_t kMistakes = 14;

[[nodiscard]] std::string_view name_of(Mistake mistake) noexcept;

struct LearnerCube {
    cube::nxn::NCube cube;
    Mistake mistake{};
};

// One learner's cubes for `lesson`, the same for the same seed. A 2x2 comes
// turned the way the lesson holds it: white's side at the bottom as D.
[[nodiscard]] std::vector<LearnerCube> learner_cubes(cube::teach::LessonId lesson,
                                                     std::uint32_t seed);

}  // namespace partial_check
