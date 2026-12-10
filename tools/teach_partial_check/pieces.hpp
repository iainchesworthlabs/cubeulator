// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once

// What can be known about a 2x2 or 3x3 from some of its sides: every cube a
// person could hold that shows those stickers there. From that, whether the
// sides seen PROVE a lesson is made (no such cube fails it), rule it out (no
// such cube meets it), or leave it open.

#include <cube/nxn/cube.hpp>
#include <cube/teach/teach.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <vector>

namespace partial_check {

using cube::nxn::NCube;
using cube::solver::Color;
using cube::solver::Face;
using cube::teach::LessonId;

// Which sides were looked at: bit n is Face n.
using SideSet = std::uint8_t;
inline constexpr int kSideSets = 64;
inline constexpr SideSet kAllSides = 0x3F;

[[nodiscard]] constexpr SideSet side_bit(Face face) noexcept {
    return static_cast<SideSet>(1U << static_cast<unsigned>(face));
}

// How far each side was turned, in quarter turns, from the way the app took it
// to be held.
using Rolls = std::array<int, 6>;

inline constexpr std::size_t kCorners = 8;
inline constexpr std::size_t kEdges = 12;

// What each place on the cube could be holding: bit (piece * turns + turn),
// a corner having three turns and an edge two. A 2x2 has no edges.
struct Places {
    std::array<std::uint32_t, kCorners> corners{};
    std::array<std::uint32_t, kEdges> edges{};
};

// What a lesson asks of the pieces: met by a cube that is within any one of
// these. A 3x3's has one; a 2x2's has one for each way of holding it.
using Condition = std::vector<Places>;

// One cube, as which piece is in each place and which way round.
struct Pieces {
    std::array<std::uint8_t, kCorners> corners{};
    std::array<std::uint8_t, kEdges> edges{};
};

class Model {
public:
    explicit Model(int size);

    [[nodiscard]] int size() const noexcept { return size_; }

    // What the stickers on `sides` of `cube` leave possible.
    [[nodiscard]] Places seen(const NCube& cube, SideSet sides, const Rolls& rolls = {}) const;

    // Whether any cube a person could hold is within `places`.
    [[nodiscard]] bool possible(const Places& places) const;
    // Whether one of those cubes meets `condition`.
    [[nodiscard]] bool can_meet(const Places& places, const Condition& condition) const;
    // Whether one of them does not.
    [[nodiscard]] bool can_fail(const Places& places, const Condition& condition) const;
    // Whether one of them meets `met` and not `failed`.
    [[nodiscard]] bool can_meet_and_fail(const Places& places, const Condition& met,
                                         const Condition& failed) const;
    // Every one of those cubes, until `visit` answers false. False if it did.
    bool each_cube(const Places& places, const std::function<bool(const Pieces&)>& visit) const;

    [[nodiscard]] NCube cube_of(const Pieces& pieces) const;
    // The pieces of a cube of this size; a 3x3's centres must be at home.
    [[nodiscard]] Pieces pieces_of(const NCube& cube) const;
    [[nodiscard]] bool meets(const Pieces& pieces, const Condition& condition) const;

    // What `lesson` makes.
    [[nodiscard]] Condition made(LessonId lesson) const;
    // What the lessons before it ask: failing this is "something earlier broke".
    [[nodiscard]] Condition before(LessonId lesson) const;

private:
    struct CornerPlace {
        std::array<std::size_t, 3> facelets{};  // clockwise, the up or down one first
        std::array<Face, 3> faces{};
    };
    struct EdgePlace {
        std::array<std::size_t, 2> facelets{};  // the one a piece's first colour leads on
        std::array<Face, 2> faces{};
    };

    [[nodiscard]] Places everything() const;
    [[nodiscard]] Places frame_condition(LessonId lesson) const;
    [[nodiscard]] Places rotated(const Places& places, std::size_t rotation) const;

    int size_;
    std::vector<CornerPlace> corner_places_;
    std::vector<EdgePlace> edge_places_;
    // The colours of each piece, in the order its home place lists its faces.
    std::vector<std::array<Color, 3>> corner_colours_;
    std::vector<std::array<Color, 2>> edge_colours_;
};

}  // namespace partial_check
