// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
#include "model.hpp"

#include <cube/nxn/geometry.hpp>

#include <ranges>

namespace cube::teach::detail {

namespace {

// The patterns of lessons.md, "The six patterns", with green in front.
constexpr Move kU{.face = Face::U, .turns = 1};
constexpr Move kU2{.face = Face::U, .turns = 2};
constexpr Move kUi{.face = Face::U, .turns = 3};
constexpr Move kD{.face = Face::D, .turns = 1};
constexpr Move kDi{.face = Face::D, .turns = 3};
constexpr Move kR{.face = Face::R, .turns = 1};
constexpr Move kRi{.face = Face::R, .turns = 3};
constexpr Move kL{.face = Face::L, .turns = 1};
constexpr Move kLi{.face = Face::L, .turns = 3};
constexpr Move kF{.face = Face::F, .turns = 1};
constexpr Move kFi{.face = Face::F, .turns = 3};

constexpr std::array kLift{kR, kU, kRi, kUi};
constexpr std::array kSlideRight{kU, kR, kUi, kRi, kUi, kFi, kU, kF};
constexpr std::array kSlideLeft{kUi, kLi, kU, kL, kU, kF, kUi, kFi};
constexpr std::array kDoor{kF, kR, kU, kRi, kUi, kFi};
constexpr std::array kFish{kR, kU, kRi, kU, kR, kU2, kRi, kU};
constexpr std::array kChase{kU, kR, kUi, kLi, kU, kRi, kUi, kL};
constexpr std::array kTwist{kRi, kDi, kR, kD};

[[nodiscard]] std::span<const Move> moves_of(Pattern pattern) noexcept {
    switch (pattern) {
        case Pattern::Lift:
            return kLift;
        case Pattern::SlideRight:
            return kSlideRight;
        case Pattern::SlideLeft:
            return kSlideLeft;
        case Pattern::Door:
            return kDoor;
        case Pattern::Fish:
            return kFish;
        case Pattern::Chase:
            return kChase;
        case Pattern::Twist:
            return kTwist;
    }
    return {};
}

}  // namespace

EdgeAt edge_at(const NCube& cube, Face a, Face b) {
    const nxn::Geometry& geometry = cube.geometry();
    for (std::size_t location = 0; location < nxn::Geometry::kEdgeLocations; ++location) {
        const auto& stickers = geometry.mid_edge(location);
        const std::size_t first = stickers.at(0);
        const std::size_t second = stickers.at(1);
        if (geometry.face_of(first) == a && geometry.face_of(second) == b) {
            return {first, second};
        }
        if (geometry.face_of(first) == b && geometry.face_of(second) == a) {
            return {second, first};
        }
    }
    return {};
}

CornerAt corner_at(const NCube& cube, const std::array<Face, 3>& sides) {
    const nxn::Geometry& geometry = cube.geometry();
    for (const auto& corner : geometry.corners()) {
        CornerAt found{};
        std::size_t matched = 0;
        for (const std::size_t sticker : corner) {
            for (std::size_t i = 0; i < sides.size(); ++i) {
                if (geometry.face_of(sticker) == sides.at(i)) {
                    found.at(i) = sticker;
                    ++matched;
                }
            }
        }
        if (matched == found.size()) {
            return found;
        }
    }
    return {};
}

bool belongs_at(const CornerAt& corner, const NCube& cube, const CornerAt& place) {
    return std::ranges::all_of(
        place, [&](std::size_t i) { return shows(cube, corner, side_colour(cube, i)); });
}

bool all_home(const NCube& cube) {
    return std::ranges::all_of(
        std::views::iota(std::size_t{0}, cube.facelets().size()),
        [&cube](std::size_t i) { return colour(cube, i) == side_colour(cube, i); });
}

Move held(Move move, Face front) {
    switch (move.face) {
        case Face::U:
        case Face::D:
            return move;
        case Face::F:
            return {.face = front, .turns = move.turns};
        case Face::R:
            return {.face = right_of(front), .turns = move.turns};
        case Face::B:
            return {.face = opposite(front), .turns = move.turns};
        case Face::L:
            return {.face = left_of(front), .turns = move.turns};
    }
    return move;
}

std::vector<Move> pattern_moves(Pattern pattern, Face front, int times) {
    std::vector<Move> moves;
    for (int i = 0; i < times; ++i) {
        for (const Move move : moves_of(pattern)) {
            moves.push_back(held(move, front));
        }
    }
    return moves;
}

std::vector<Move> undo_pattern_moves(Pattern pattern, Face front, int times) {
    std::vector<Move> moves;
    for (int i = 0; i < times; ++i) {
        for (const Move move : std::views::reverse(moves_of(pattern))) {
            moves.push_back(held(move.inverse(), front));
        }
    }
    return moves;
}

void turn_by(NCube& cube, std::span<const Move> moves) {
    for (const Move move : moves) {
        cube.apply(move);
    }
}

NCube turned(NCube cube, std::span<const Move> moves) {
    turn_by(cube, moves);
    return cube;
}

NCube top_turned(NCube cube, int quarters) {
    if (quarters != 0) {
        cube.apply(Move{.face = Face::U, .turns = quarters});
    }
    return cube;
}

}  // namespace cube::teach::detail
