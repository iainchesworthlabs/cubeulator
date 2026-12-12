// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once

// The cube as the lessons talk about it, private to the teaching engine: held as
// solver::Cube::solved() is, yellow up, white down, green in front. Pieces are
// named by the sides they are between, and the patterns are made with any side
// in front. A cube held some other way is turned into this frame first
// (standing.cpp).

#include <cube/nxn/cube.hpp>
#include <cube/solver/cube.hpp>
#include <cube/solver/outside_view.hpp>
#include <cube/teach/teach.hpp>

#include <algorithm>
#include <array>
#include <cstddef>
#include <span>
#include <vector>

namespace cube::teach::detail {

using nxn::NCube;
using solver::Color;
using solver::Face;
using solver::Move;
using solver::opposite;
using solver::right_of;

// The four sides, going round to the right from the green one.
inline constexpr std::array<Face, 4> kSides{Face::F, Face::R, Face::B, Face::L};

// The side on the left of someone with `side` in front of them.
[[nodiscard]] constexpr Face left_of(Face side) noexcept {
    return opposite(right_of(side));
}

// The turns of the top there are to try, nearest first: none, one either way,
// then two.
inline constexpr std::array<int, 4> kTopTurns{0, 1, 3, 2};

// How much turning `quarters` of the top is: 0, 1 or 2.
[[nodiscard]] constexpr int cost_of(int quarters) noexcept {
    return quarters == 3 ? 1 : quarters;
}

// Where what is above `side` is after `quarters` turns of the top. A turn of the
// top carries the front to the left.
[[nodiscard]] constexpr Face after_top_turns(Face side, int quarters) noexcept {
    for (int i = 0; i < quarters; ++i) {
        side = left_of(side);
    }
    return side;
}

// The quarter turns of the top that carry what is above `from` to above `to`.
[[nodiscard]] constexpr int top_turns(Face from, Face to) noexcept {
    int quarters = 0;
    while (quarters < 3 && after_top_turns(from, quarters) != to) {
        ++quarters;
    }
    return quarters;
}

// The side whose centre is `colour`. The colour is one of the four side ones.
[[nodiscard]] constexpr Face side_of_colour(Color colour) noexcept {
    for (const Face side : kSides) {
        if (solver::canonical_color(side) == colour) {
            return side;
        }
    }
    return Face::F;
}

// An edge's two stickers, or a corner's three, in the order its sides were
// named.
using EdgeAt = std::array<std::size_t, 2>;
using CornerAt = std::array<std::size_t, 3>;

[[nodiscard]] EdgeAt edge_at(const NCube& cube, Face a, Face b);  // a 3x3 only
[[nodiscard]] CornerAt corner_at(const NCube& cube, const std::array<Face, 3>& sides);

// The edge above `side`, its top sticker first.
[[nodiscard]] inline EdgeAt top_edge(const NCube& cube, Face side) {
    return edge_at(cube, Face::U, side);
}
// The middle edge at the front right when `front` is in front, front sticker
// first.
[[nodiscard]] inline EdgeAt middle_edge(const NCube& cube, Face front) {
    return edge_at(cube, front, right_of(front));
}
// The top corner at the front right when `front` is in front, top sticker first.
[[nodiscard]] inline CornerAt top_corner(const NCube& cube, Face front) {
    return corner_at(cube, {Face::U, front, right_of(front)});
}
// The corner under it, bottom sticker first.
[[nodiscard]] inline CornerAt bottom_corner(const NCube& cube, Face front) {
    return corner_at(cube, {Face::D, front, right_of(front)});
}

[[nodiscard]] inline Color colour(const NCube& cube, std::size_t facelet) {
    return cube.facelet(facelet);
}
// The colour the side that sticker is on is meant to be.
[[nodiscard]] inline Color side_colour(const NCube& cube, std::size_t facelet) {
    return solver::canonical_color(cube.geometry().face_of(facelet));
}

// Whether the piece there is the one that belongs there, the right way round.
template <std::size_t N>
[[nodiscard]] bool is_home(const NCube& cube, const std::array<std::size_t, N>& at) {
    return std::ranges::all_of(
        at, [&cube](std::size_t i) { return colour(cube, i) == side_colour(cube, i); });
}

template <std::size_t N>
[[nodiscard]] bool shows(const NCube& cube, const std::array<std::size_t, N>& at, Color wanted) {
    return std::ranges::any_of(
        at, [&cube, wanted](std::size_t i) { return colour(cube, i) == wanted; });
}

// Whether the corner at `corner` has the colours of the sides that meet at
// `place`, whichever way round: it is the one that belongs there.
[[nodiscard]] bool belongs_at(const CornerAt& corner, const NCube& cube, const CornerAt& place);

// Whether every sticker is its side's colour.
[[nodiscard]] bool all_home(const NCube& cube);

// A move written for green in front, made with `front` in front instead and
// yellow still on top.
[[nodiscard]] Move held(Move move, Face front);

// `pattern`, `times` times over, with `front` in front.
[[nodiscard]] std::vector<Move> pattern_moves(Pattern pattern, Face front, int times = 1);
// What undoes it.
[[nodiscard]] std::vector<Move> undo_pattern_moves(Pattern pattern, Face front, int times = 1);

void turn_by(NCube& cube, std::span<const Move> moves);
[[nodiscard]] NCube turned(NCube cube, std::span<const Move> moves);
[[nodiscard]] NCube top_turned(NCube cube, int quarters);

}  // namespace cube::teach::detail
