// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
#include "pieces.hpp"

#include <cube/nxn/geometry.hpp>
#include <cube/solver/cube.hpp>
#include <cube/vision/side_grid.hpp>

#include <algorithm>
#include <bit>
#include <optional>
#include <ranges>

namespace partial_check {

namespace {

namespace nxn = cube::nxn;

// Every code there is: eight corners three ways, or twelve edges two ways.
constexpr std::uint32_t kEveryCode = 0xFFFFFFU;

// The ways of holding a cube.
constexpr std::size_t kHolds = 24;

// Pieces put in places, each used once, with their turns adding up to a whole
// number of turns (a cube's own rule). `Count` places, `Turns` ways round.
template <std::size_t Count, int Turns>
class Matching {
public:
    using Codes = std::array<std::uint8_t, Count>;

    explicit Matching(const std::array<std::uint32_t, Count>& places) : places_(places) {}

    // Calls `visit` with each way there is and whether its permutation is odd,
    // until it answers false.
    template <typename Visit>
    bool walk(const Visit& visit) {
        return step(0U, 0U, 0, visit);
    }

private:
    static constexpr std::uint32_t kOnePiece = (1U << static_cast<unsigned>(Turns)) - 1U;

    template <typename Visit>
    bool step(unsigned placed, std::uint32_t used, int turned, const Visit& visit) {
        // The place with the fewest pieces left to try.
        std::size_t best = Count;
        std::uint32_t options = 0;
        std::uint32_t reachable = used;
        int fewest = 33;
        for (std::size_t at = 0; at < Count; ++at) {
            if ((placed & (1U << at)) != 0U) {
                continue;
            }
            const std::uint32_t open = places_.at(at) & ~used;
            reachable |= open;
            const int count = std::popcount(open);
            if (count == 0) {
                return true;
            }
            if (count < fewest) {
                fewest = count;
                best = at;
                options = open;
            }
        }
        if (best == Count) {
            return turned % Turns != 0 || visit(codes_, odd());
        }
        // A piece that no place left can take ends this branch.
        for (std::size_t piece = 0; piece < Count; ++piece) {
            if (((reachable >> (piece * Turns)) & kOnePiece) == 0U) {
                return true;
            }
        }
        while (options != 0U) {
            const int code = std::countr_zero(options);
            options &= options - 1U;
            codes_.at(best) = static_cast<std::uint8_t>(code);
            const auto shift = static_cast<unsigned>((code / Turns) * Turns);
            if (!step(placed | (1U << best), used | (kOnePiece << shift), turned + (code % Turns),
                      visit)) {
                return false;
            }
        }
        return true;
    }

    [[nodiscard]] bool odd() const {
        unsigned seen = 0U;
        std::size_t swaps = 0;
        for (std::size_t start = 0; start < Count; ++start) {
            std::size_t length = 0;
            for (std::size_t at = start; (seen & (1U << at)) == 0U;
                 at = static_cast<std::size_t>(codes_.at(at)) / Turns) {
                seen |= 1U << at;
                ++length;
            }
            swaps += length > 0 ? length - 1 : 0;
        }
        return swaps % 2 != 0;
    }

    const std::array<std::uint32_t, Count>& places_;
    Codes codes_{};
};

using Corners = Matching<kCorners, 3>;
using Edges = Matching<kEdges, 2>;

// Which parities (bit 0 even, bit 1 odd) there is a way for.
template <typename Kind, typename Array>
[[nodiscard]] unsigned parities(const Array& places) {
    unsigned found = 0U;
    Kind(places).walk([&found](const auto&, bool odd) {
        found |= odd ? 2U : 1U;
        return found != 3U;
    });
    return found;
}

[[nodiscard]] Places both(const Places& a, const Places& b) {
    Places out;
    for (std::size_t i = 0; i < kCorners; ++i) {
        out.corners.at(i) = a.corners.at(i) & b.corners.at(i);
    }
    for (std::size_t i = 0; i < kEdges; ++i) {
        out.edges.at(i) = a.edges.at(i) & b.edges.at(i);
    }
    return out;
}

// The up and down faces lead, then front and back, then left and right.
[[nodiscard]] int rank_of(Face face) {
    switch (nxn::axis_of(face)) {
        case nxn::Axis::Y:
            return 0;
        case nxn::Axis::Z:
            return 1;
        case nxn::Axis::X:
            return 2;
    }
    return 2;
}

}  // namespace

Model::Model(int size) : size_(size) {
    const nxn::Geometry& geometry = nxn::Geometry::of(size);
    for (const auto& stickers : geometry.corners()) {
        // The geometry lists them up/down, side, front/back: clockwise or not by
        // how many of the three faces are on the negative end of their axis.
        const bool clockwise =
            std::ranges::count_if(
                stickers,
                [&geometry](std::uint16_t i) { return !nxn::is_positive(geometry.face_of(i)); }) %
                2 ==
            0;
        CornerPlace place;
        place.facelets = {stickers.at(0), stickers.at(clockwise ? 1 : 2),
                          stickers.at(clockwise ? 2 : 1)};
        std::array<Color, 3> colours{};
        for (std::size_t i = 0; i < 3; ++i) {
            place.faces.at(i) = geometry.face_of(place.facelets.at(i));
            colours.at(i) = cube::solver::canonical_color(place.faces.at(i));
        }
        corner_places_.push_back(place);
        corner_colours_.push_back(colours);
    }
    if (size != 3) {
        return;
    }
    for (std::size_t location = 0; location < nxn::Geometry::kEdgeLocations; ++location) {
        const auto& stickers = geometry.mid_edge(location);
        const bool in_order =
            rank_of(geometry.face_of(stickers.at(0))) < rank_of(geometry.face_of(stickers.at(1)));
        EdgePlace place;
        place.facelets = {stickers.at(in_order ? 0 : 1), stickers.at(in_order ? 1 : 0)};
        std::array<Color, 2> colours{};
        for (std::size_t i = 0; i < 2; ++i) {
            place.faces.at(i) = geometry.face_of(place.facelets.at(i));
            colours.at(i) = cube::solver::canonical_color(place.faces.at(i));
        }
        edge_places_.push_back(place);
        edge_colours_.push_back(colours);
    }
}

Places Model::everything() const {
    Places places;
    places.corners.fill(kEveryCode);
    places.edges.fill(size_ == 3 ? kEveryCode : 0U);
    return places;
}

Places Model::seen(const NCube& cube, SideSet sides, const Rolls& rolls) const {
    const nxn::Geometry& geometry = cube.geometry();
    std::vector<std::optional<Color>> stickers(geometry.facelet_count());
    for (const Face face : cube::solver::kAllFaces) {
        if ((sides & side_bit(face)) == 0) {
            continue;
        }
        const std::size_t first = geometry.index(face, 0, 0);
        const int roll = rolls.at(static_cast<std::size_t>(face));
        for (std::size_t cell = 0; cell < geometry.face_area(); ++cell) {
            stickers.at(first + cell) =
                cube.facelet(first + cube::vision::rolled_cell(size_, roll, cell));
        }
    }
    Places places = everything();
    for (std::size_t at = 0; at < corner_places_.size(); ++at) {
        for (std::size_t code = 0; code < 24; ++code) {
            for (std::size_t i = 0; i < 3; ++i) {
                const auto& shown =
                    stickers.at(corner_places_.at(at).facelets.at((i + (code % 3)) % 3));
                if (shown && *shown != corner_colours_.at(code / 3).at(i)) {
                    places.corners.at(at) &= ~(1U << code);
                    break;
                }
            }
        }
    }
    for (std::size_t at = 0; at < edge_places_.size(); ++at) {
        for (std::size_t code = 0; code < 24; ++code) {
            for (std::size_t i = 0; i < 2; ++i) {
                const auto& shown =
                    stickers.at(edge_places_.at(at).facelets.at((i + (code % 2)) % 2));
                if (shown && *shown != edge_colours_.at(code / 2).at(i)) {
                    places.edges.at(at) &= ~(1U << code);
                    break;
                }
            }
        }
    }
    return places;
}

bool Model::possible(const Places& places) const {
    const unsigned corners = parities<Corners>(places.corners);
    if (size_ != 3) {
        return corners != 0U;
    }
    // A 3x3's corners and edges are permuted with the same parity.
    return corners != 0U && (corners & parities<Edges>(places.edges)) != 0U;
}

bool Model::can_meet(const Places& places, const Condition& condition) const {
    return std::ranges::any_of(condition,
                               [&](const Places& one) { return possible(both(places, one)); });
}

bool Model::can_fail(const Places& places, const Condition& condition) const {
    if (condition.size() != 1) {
        return !each_cube(places, [&](const Pieces& pieces) { return meets(pieces, condition); });
    }
    // To fail it, some one place has to hold something it does not allow.
    const Places& allowed = condition.front();
    for (std::size_t at = 0; at < kCorners; ++at) {
        Places other = places;
        other.corners.at(at) &= ~allowed.corners.at(at);
        if (other.corners.at(at) != 0U && possible(other)) {
            return true;
        }
    }
    for (std::size_t at = 0; at < edge_places_.size(); ++at) {
        Places other = places;
        other.edges.at(at) &= ~allowed.edges.at(at);
        if (other.edges.at(at) != 0U && possible(other)) {
            return true;
        }
    }
    return false;
}

bool Model::can_meet_and_fail(const Places& places, const Condition& met,
                              const Condition& failed) const {
    return std::ranges::any_of(
        met, [&](const Places& one) { return can_fail(both(places, one), failed); });
}

bool Model::each_cube(const Places& places, const std::function<bool(const Pieces&)>& visit) const {
    return Corners(places.corners).walk([&](const Corners::Codes& corners, bool odd) {
        Pieces pieces;
        pieces.corners = corners;
        if (size_ != 3) {
            return visit(pieces);
        }
        return Edges(places.edges).walk([&](const Edges::Codes& edges, bool edges_odd) {
            if (edges_odd != odd) {
                return true;
            }
            pieces.edges = edges;
            return visit(pieces);
        });
    });
}

NCube Model::cube_of(const Pieces& pieces) const {
    const nxn::Geometry& geometry = nxn::Geometry::of(size_);
    std::vector<Color> stickers(geometry.facelet_count());
    // The centres, which nothing below writes over.
    for (std::size_t i = 0; i < stickers.size(); ++i) {
        stickers.at(i) = cube::solver::canonical_color(geometry.face_of(i));
    }
    for (std::size_t at = 0; at < corner_places_.size(); ++at) {
        const std::size_t code = pieces.corners.at(at);
        for (std::size_t i = 0; i < 3; ++i) {
            stickers.at(corner_places_.at(at).facelets.at((i + (code % 3)) % 3)) =
                corner_colours_.at(code / 3).at(i);
        }
    }
    for (std::size_t at = 0; at < edge_places_.size(); ++at) {
        const std::size_t code = pieces.edges.at(at);
        for (std::size_t i = 0; i < 2; ++i) {
            stickers.at(edge_places_.at(at).facelets.at((i + (code % 2)) % 2)) =
                edge_colours_.at(code / 2).at(i);
        }
    }
    return NCube::from_facelets(size_, stickers).value();
}

Pieces Model::pieces_of(const NCube& cube) const {
    const Places places = seen(cube, kAllSides);
    Pieces pieces;
    for (std::size_t at = 0; at < corner_places_.size(); ++at) {
        pieces.corners.at(at) = static_cast<std::uint8_t>(std::countr_zero(places.corners.at(at)));
    }
    for (std::size_t at = 0; at < edge_places_.size(); ++at) {
        pieces.edges.at(at) = static_cast<std::uint8_t>(std::countr_zero(places.edges.at(at)));
    }
    return pieces;
}

bool Model::meets(const Pieces& pieces, const Condition& condition) const {
    return std::ranges::any_of(condition, [&](const Places& one) {
        for (std::size_t at = 0; at < corner_places_.size(); ++at) {
            if ((one.corners.at(at) & (1U << pieces.corners.at(at))) == 0U) {
                return false;
            }
        }
        for (std::size_t at = 0; at < edge_places_.size(); ++at) {
            if ((one.edges.at(at) & (1U << pieces.edges.at(at))) == 0U) {
                return false;
            }
        }
        return true;
    });
}

Places Model::frame_condition(LessonId lesson) const {
    Places places = everything();
    const auto has = [](const auto& faces, Face face) {
        return std::ranges::find(faces, face) != faces.end();
    };
    const auto keep_corners = [&](const auto& allowed) {
        for (std::size_t at = 0; at < corner_places_.size(); ++at) {
            for (std::size_t code = 0; code < 24; ++code) {
                if (!allowed(at, code / 3, code % 3)) {
                    places.corners.at(at) &= ~(1U << code);
                }
            }
        }
    };
    const auto keep_edges = [&](const auto& allowed) {
        for (std::size_t at = 0; at < edge_places_.size(); ++at) {
            for (std::size_t code = 0; code < 24; ++code) {
                if (!allowed(at, code / 2, code % 2)) {
                    places.edges.at(at) &= ~(1U << code);
                }
            }
        }
    };
    const auto bottom_corners_home = [&] {
        keep_corners([&](std::size_t at, std::size_t piece, std::size_t turn) {
            return !has(corner_places_.at(at).faces, Face::D) || (piece == at && turn == 0);
        });
    };
    const auto top_corners_placed = [&] {
        keep_corners([&](std::size_t at, std::size_t piece, std::size_t) {
            return !has(corner_places_.at(at).faces, Face::U) || piece == at;
        });
    };
    // Edges are home where `wanted` says their place matters.
    const auto edges_home_where = [&](const auto& wanted) {
        keep_edges([&](std::size_t at, std::size_t piece, std::size_t turn) {
            return !wanted(edge_places_.at(at).faces) || (piece == at && turn == 0);
        });
    };
    const auto cross = [&] {
        edges_home_where([&](const auto& faces) { return has(faces, Face::D); });
    };
    const auto first_layer = [&] {
        cross();
        bottom_corners_home();
    };
    const auto two_layers = [&] {
        first_layer();
        edges_home_where([&](const auto& faces) { return !has(faces, Face::U); });
    };

    switch (lesson) {
        case LessonId::Meet3:
        case LessonId::Meet2:
            break;
        case LessonId::Daisy:
            keep_edges([&](std::size_t at, std::size_t piece, std::size_t turn) {
                // White leads on the four edges that have it.
                if (edge_colours_.at(piece).at(0) != Color::White) {
                    return true;
                }
                return edge_places_.at(at).faces.at(turn) == Face::U || (piece == at && turn == 0);
            });
            break;
        case LessonId::WhiteCross:
            cross();
            break;
        case LessonId::WhiteCorners:
            first_layer();
            break;
        case LessonId::MiddleLayer:
            two_layers();
            break;
        case LessonId::YellowCross:
            two_layers();
            keep_edges([&](std::size_t at, std::size_t piece, std::size_t turn) {
                const EdgePlace& place = edge_places_.at(at);
                if (!has(place.faces, Face::U)) {
                    return true;
                }
                // Yellow is on top.
                const std::size_t top = place.faces.at(0) == Face::U ? 0 : 1;
                return edge_colours_.at(piece).at((top + 2 - turn) % 2) == Color::Yellow;
            });
            break;
        case LessonId::MatchEdges:
            two_layers();
            edges_home_where([&](const auto& faces) { return has(faces, Face::U); });
            break;
        case LessonId::PlaceCorners3:
            two_layers();
            edges_home_where([&](const auto& faces) { return has(faces, Face::U); });
            top_corners_placed();
            break;
        case LessonId::WhiteSide2:
            bottom_corners_home();
            break;
        case LessonId::PlaceCorners2:
            bottom_corners_home();
            top_corners_placed();
            break;
        case LessonId::TwistCorners3:
        case LessonId::TwistCorners2:
            keep_corners([](std::size_t at, std::size_t piece, std::size_t turn) {
                return piece == at && turn == 0;
            });
            edges_home_where([](const auto&) { return true; });
            break;
    }
    return places;
}

Places Model::rotated(const Places& places, std::size_t rotation) const {
    const nxn::Geometry& geometry = nxn::Geometry::of(size_);
    const nxn::Permutation& permutation = geometry.rotation_permutation(rotation);
    const nxn::Permutation back = nxn::inverse(permutation);
    Places out;
    for (std::size_t at = 0; at < corner_places_.size(); ++at) {
        const CornerPlace& from = corner_places_.at(at);
        // The place this one is once the whole cube is turned.
        const std::size_t moved = back.at(from.facelets.at(0));
        const auto to = std::ranges::find_if(corner_places_, [moved](const CornerPlace& place) {
            return std::ranges::find(place.facelets, moved) != place.facelets.end();
        });
        const auto there = static_cast<std::size_t>(to - corner_places_.begin());
        for (std::size_t code = 0; code < 24; ++code) {
            std::vector<Color> stickers(geometry.facelet_count(), Color::White);
            for (std::size_t i = 0; i < 3; ++i) {
                stickers.at(from.facelets.at((i + (code % 3)) % 3)) =
                    corner_colours_.at(code / 3).at(i);
            }
            for (std::size_t then = 0; then < 24; ++then) {
                bool same = true;
                for (std::size_t i = 0; i < 3 && same; ++i) {
                    const std::size_t facelet = to->facelets.at((i + (then % 3)) % 3);
                    same =
                        stickers.at(permutation.at(facelet)) == corner_colours_.at(then / 3).at(i);
                }
                if (same && (places.corners.at(there) & (1U << then)) != 0U) {
                    out.corners.at(at) |= 1U << code;
                }
            }
        }
    }
    return out;
}

Condition Model::made(LessonId lesson) const {
    const Places frame = frame_condition(lesson);
    if (size_ == 3) {
        return {frame};
    }
    Condition any;
    for (std::size_t rotation = 0; rotation < kHolds; ++rotation) {
        any.push_back(rotated(frame, rotation));
    }
    return any;
}

Condition Model::before(LessonId lesson) const {
    switch (lesson) {
        case LessonId::Meet3:
        case LessonId::Meet2:
        case LessonId::Daisy:
        case LessonId::WhiteSide2:
            return {everything()};
        case LessonId::WhiteCross: {
            // No white edge has strayed to show white on a side.
            Places places = everything();
            for (std::size_t at = 0; at < edge_places_.size(); ++at) {
                for (std::size_t code = 0; code < 24; ++code) {
                    const Face white_on = edge_places_.at(at).faces.at(code % 2);
                    if (edge_colours_.at(code / 2).at(0) == Color::White && white_on != Face::U &&
                        white_on != Face::D) {
                        places.edges.at(at) &= ~(1U << code);
                    }
                }
            }
            return {places};
        }
        case LessonId::WhiteCorners:
        case LessonId::MiddleLayer:
        case LessonId::YellowCross:
        case LessonId::MatchEdges:
        case LessonId::PlaceCorners3:
        case LessonId::TwistCorners3:
        case LessonId::PlaceCorners2:
        case LessonId::TwistCorners2:
            break;
    }
    return made(static_cast<LessonId>(static_cast<std::uint8_t>(lesson) - 1U));
}

}  // namespace partial_check
