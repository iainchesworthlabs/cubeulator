// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
// Every step here does what the lesson's words in docs/design/teaching/lessons.md
// say to do: it uses only the pattern the lesson teaches and holds the cube the
// way the lesson says, and nothing is searched but where the words say "spin the
// top until".
#include "method.hpp"

#include <cube/nxn/geometry.hpp>

#include <ranges>
#include <utility>

namespace cube::teach::detail {

namespace {

template <std::size_t N>
[[nodiscard]] std::vector<std::size_t> stickers_of(const std::array<std::size_t, N>& at) {
    return {at.begin(), at.end()};
}

[[nodiscard]] std::vector<std::size_t> top_corner_stickers(const NCube& cube) {
    std::vector<std::size_t> all;
    for (const Face side : kSides) {
        const CornerAt at = top_corner(cube, side);
        all.insert(all.end(), at.begin(), at.end());
    }
    return all;
}

[[nodiscard]] Step spin_top(int quarters, Face front, std::vector<std::size_t> piece,
                            LessonId lesson) {
    return {
        .piece = std::move(piece),
        .front = front,
        .turns = {Move{.face = Face::U, .turns = quarters}},
        .lesson = lesson,
    };
}

// A pattern to do, and how many times in a row.
struct Play {
    Pattern pattern{};
    Face front{};
    int times = 1;
};

[[nodiscard]] Step do_pattern(Play play, std::vector<std::size_t> piece, LessonId lesson) {
    return {
        .piece = std::move(piece),
        .pattern = play.pattern,
        .front = play.front,
        .turns = pattern_moves(play.pattern, play.front, play.times),
        .lesson = lesson,
    };
}

// --- The daisy and the white cross ------------------------------------------

enum class Petal : std::uint8_t {
    Home,    // in the cross, under its own centre
    Up,      // a petal: on top, white up
    Under,   // underneath with white down, but under the wrong centre
    Astray,  // anywhere else: white faces a side
};

struct WhiteEdge {
    EdgeAt at{};  // the white sticker first
    Face white_on{};
    Face other_on{};
    Petal state = Petal::Astray;
};

[[nodiscard]] std::vector<WhiteEdge> white_edges(const NCube& cube) {
    const nxn::Geometry& geometry = cube.geometry();
    std::vector<WhiteEdge> edges;
    for (std::size_t location = 0; location < nxn::Geometry::kEdgeLocations; ++location) {
        const auto& stickers = geometry.mid_edge(location);
        EdgeAt at{stickers.at(0), stickers.at(1)};
        if (colour(cube, at.at(1)) == Color::White) {
            std::swap(at.at(0), at.at(1));
        }
        if (colour(cube, at.at(0)) != Color::White) {
            continue;
        }
        WhiteEdge edge{
            .at = at,
            .white_on = geometry.face_of(at.at(0)),
            .other_on = geometry.face_of(at.at(1)),
        };
        if (edge.white_on == Face::U) {
            edge.state = Petal::Up;
        } else if (edge.white_on == Face::D) {
            edge.state =
                colour(cube, at.at(1)) == side_colour(cube, at.at(1)) ? Petal::Home : Petal::Under;
        }
        edges.push_back(edge);
    }
    return edges;
}

[[nodiscard]] int count_of(const NCube& cube, Petal state) {
    return static_cast<int>(std::ranges::count(white_edges(cube), state, &WhiteEdge::state));
}

// The turn of the top, if any, that leaves no petal above `side`, so that
// turning that side knocks none off. While an edge has still to come up there are
// three petals at most, so there is always one.
[[nodiscard]] std::vector<Move> clear_above(const NCube& cube, Face side) {
    for (const int quarters : kTopTurns) {
        const NCube spun = top_turned(cube, quarters);
        if (colour(spun, top_edge(spun, side).at(0)) != Color::White) {
            if (quarters == 0) {
                return {};
            }
            return {Move{.face = Face::U, .turns = quarters}};
        }
    }
    return {};
}

// A way of bringing one white edge up to be a petal.
struct Way {
    std::vector<Move> turns;
    Face front{};
};

// From the middle layer, white facing `facing` and the other sticker on the side
// `beside` it: a quarter turn of that side carries white to the top.
[[nodiscard]] std::vector<Move> up_from_middle(const NCube& cube, Face facing, Face beside) {
    std::vector<Move> turns = clear_above(cube, beside);
    turns.push_back({.face = beside, .turns = beside == right_of(facing) ? 1 : 3});
    return turns;
}

[[nodiscard]] std::vector<Way> ways_up(const NCube& cube, const WhiteEdge& edge) {
    if (edge.state == Petal::Under) {
        // White is underneath: the side twice carries it to the top.
        std::vector<Move> turns = clear_above(cube, edge.other_on);
        turns.push_back({.face = edge.other_on, .turns = 2});
        return {Way{.turns = std::move(turns), .front = edge.other_on}};
    }
    const Face facing = edge.white_on;
    if (edge.other_on != Face::U && edge.other_on != Face::D) {
        return {Way{.turns = up_from_middle(cube, facing, edge.other_on), .front = facing}};
    }
    // White faces a side from the top or the bottom: a quarter turn of that side,
    // either way, puts the edge in the middle, and from there it comes up. When
    // the edge is underneath, that turn takes down whatever is on top of the
    // side, so a petal there is spun out of the way first.
    const std::vector<Move> clear =
        edge.other_on == Face::D ? clear_above(cube, facing) : std::vector<Move>{};
    const Color other = colour(cube, edge.at.at(1));
    std::vector<Way> ways;
    for (const int quarters : {1, 3}) {
        std::vector<Move> turns = clear;
        turns.push_back({.face = facing, .turns = quarters});
        const NCube after = turned(cube, turns);
        for (const WhiteEdge& moved : white_edges(after)) {
            if (colour(after, moved.at.at(1)) != other) {
                continue;
            }
            std::vector<Move> whole = turns;
            const std::vector<Move> rest = up_from_middle(after, facing, moved.other_on);
            whole.insert(whole.end(), rest.begin(), rest.end());
            ways.push_back({.turns = std::move(whole), .front = facing});
        }
    }
    return ways;
}

// Brings up the white edge that comes up most easily: knocking out as little of
// the cross as can be, then in the fewest turns. No petal is lost on the way.
[[nodiscard]] Step daisy_step(const NCube& cube, bool strayed_only) {
    const int home = count_of(cube, Petal::Home);
    Step best;
    std::pair<int, std::size_t> best_cost{5, 0};
    for (const WhiteEdge& edge : white_edges(cube)) {
        const bool wanted =
            edge.state == Petal::Astray || (!strayed_only && edge.state == Petal::Under);
        if (!wanted) {
            continue;
        }
        for (Way& way : ways_up(cube, edge)) {
            const int lost = std::max(0, home - count_of(turned(cube, way.turns), Petal::Home));
            const std::pair<int, std::size_t> cost{lost, way.turns.size()};
            if (cost < best_cost) {
                best_cost = cost;
                best = {
                    .piece = stickers_of(edge.at),
                    .front = way.front,
                    .turns = std::move(way.turns),
                    .lesson = LessonId::Daisy,
                };
            }
        }
    }
    return best;
}

[[nodiscard]] Step cross_step(const NCube& cube) {
    if (count_of(cube, Petal::Astray) > 0) {
        return daisy_step(cube, true);
    }
    const std::vector<WhiteEdge> edges = white_edges(cube);
    // A petal dropped under the wrong centre comes back up first.
    for (const WhiteEdge& edge : edges) {
        if (edge.state != Petal::Under) {
            continue;
        }
        std::vector<Move> turns = clear_above(cube, edge.other_on);
        turns.push_back({.face = edge.other_on, .turns = 2});
        return {
            .piece = stickers_of(edge.at),
            .front = edge.other_on,
            .turns = std::move(turns),
            .lesson = LessonId::WhiteCross,
            .takes_out = true,
        };
    }
    // Then the petal nearest its centre: spin it over the centre of its other
    // colour and turn that side twice.
    Step best;
    int best_cost = 3;
    for (const WhiteEdge& edge : edges) {
        if (edge.state != Petal::Up) {
            continue;
        }
        const Face centre = side_of_colour(colour(cube, edge.at.at(1)));
        const int quarters = top_turns(edge.other_on, centre);
        if (cost_of(quarters) >= best_cost) {
            continue;
        }
        best_cost = cost_of(quarters);
        std::vector<Move> turns;
        if (quarters != 0) {
            turns.push_back({.face = Face::U, .turns = quarters});
        }
        turns.push_back({.face = centre, .turns = 2});
        best = {
            .piece = stickers_of(edge.at),
            .front = centre,
            .turns = std::move(turns),
            .lesson = LessonId::WhiteCross,
        };
    }
    return best;
}

// --- The white corners (and the 2x2's white side) ---------------------------

// The side to have in front for the space this corner belongs in to be at the
// front right.
[[nodiscard]] Face space_for(const NCube& cube, const CornerAt& at) {
    for (const Face side : kSides) {
        if (belongs_at(at, cube, bottom_corner(cube, side))) {
            return side;
        }
    }
    return Face::F;
}

[[nodiscard]] Step corners_step(const NCube& cube, LessonId lesson) {
    // A white corner on top: the one needing the least spinning to be above its
    // space.
    CornerAt best{};
    Face space{};
    int quarters = 0;
    int best_cost = 3;
    for (const Face side : kSides) {
        const CornerAt at = top_corner(cube, side);
        if (!shows(cube, at, Color::White)) {
            continue;
        }
        const Face its_space = space_for(cube, at);
        const int turns = top_turns(side, its_space);
        if (cost_of(turns) < best_cost) {
            best_cost = cost_of(turns);
            best = at;
            space = its_space;
            quarters = turns;
        }
    }
    if (best_cost < 3) {
        if (quarters != 0) {
            return spin_top(quarters, space, stickers_of(best), lesson);
        }
        // The Lift until it drops in with white underneath: one, three or five
        // goes, by which way round it is.
        int times = 1;
        while (times < 5 && !is_home(turned(cube, pattern_moves(Pattern::Lift, space, times)),
                                     bottom_corner(cube, space))) {
            times += 2;
        }
        return do_pattern({.pattern = Pattern::Lift, .front = space, .times = times},
                          stickers_of(best), lesson);
    }
    // None on top, so one underneath is wrong: one Lift brings it up.
    for (const Face side : kSides) {
        const CornerAt at = bottom_corner(cube, side);
        if (shows(cube, at, Color::White) && !is_home(cube, at)) {
            Step step =
                do_pattern({.pattern = Pattern::Lift, .front = side}, stickers_of(at), lesson);
            step.takes_out = true;
            return step;
        }
    }
    return {};
}

// --- The middle layer -------------------------------------------------------

[[nodiscard]] Step middle_step(const NCube& cube) {
    // An edge on top with no yellow: the one needing the least spinning to make
    // the upside-down T.
    EdgeAt best{};
    Face front{};
    int quarters = 0;
    int best_cost = 3;
    for (const Face side : kSides) {
        const EdgeAt at = top_edge(cube, side);
        if (shows(cube, at, Color::Yellow)) {
            continue;
        }
        const Face centre = side_of_colour(colour(cube, at.at(1)));
        const int turns = top_turns(side, centre);
        if (cost_of(turns) < best_cost) {
            best_cost = cost_of(turns);
            best = at;
            front = centre;
            quarters = turns;
        }
    }
    if (best_cost < 3) {
        if (quarters != 0) {
            return spin_top(quarters, front, stickers_of(best), LessonId::MiddleLayer);
        }
        const bool goes_right =
            colour(cube, best.at(0)) == solver::canonical_color(right_of(front));
        return do_pattern(
            {.pattern = goes_right ? Pattern::SlideRight : Pattern::SlideLeft, .front = front},
            stickers_of(best), LessonId::MiddleLayer);
    }
    // None on top, so one in the middle is wrong: the Slide to the right brings
    // it out.
    for (const Face side : kSides) {
        const EdgeAt at = middle_edge(cube, side);
        if (!is_home(cube, at)) {
            Step step = do_pattern({.pattern = Pattern::SlideRight, .front = side}, stickers_of(at),
                                   LessonId::MiddleLayer);
            step.takes_out = true;
            return step;
        }
    }
    return {};
}

// --- The yellow cross -------------------------------------------------------

// The sides whose top edge has yellow on top.
[[nodiscard]] std::vector<Face> yellow_up(const NCube& cube) {
    std::vector<Face> sides;
    for (const Face side : kSides) {
        if (colour(cube, top_edge(cube, side).at(0)) == Color::Yellow) {
            sides.push_back(side);
        }
    }
    return sides;
}

[[nodiscard]] Step yellow_cross_step(const NCube& cube) {
    const std::vector<Face> up = yellow_up(cube);
    std::vector<std::size_t> shape{cube.geometry().face_centre(Face::U)};
    for (const Face side : up) {
        shape.push_back(top_edge(cube, side).at(0));
    }
    // A dot takes the Door as it is. A line is held left to right, an L with its
    // arms to the back and the left.
    if (up.size() == 2) {
        const bool line = up.at(1) == opposite(up.at(0));
        const std::array<Face, 2> wanted =
            line ? std::array{Face::L, Face::R} : std::array{Face::B, Face::L};
        for (const int quarters : kTopTurns) {
            if (std::ranges::all_of(up, [&](Face side) {
                    const Face then = after_top_turns(side, quarters);
                    return then == wanted.at(0) || then == wanted.at(1);
                })) {
                if (quarters != 0) {
                    return spin_top(quarters, Face::F, std::move(shape), LessonId::YellowCross);
                }
                break;
            }
        }
    }
    return do_pattern({.pattern = Pattern::Door, .front = Face::F}, std::move(shape),
                      LessonId::YellowCross);
}

// --- Matching the edges -----------------------------------------------------

// The top edges that would be over their own centres after `quarters` turns of
// the top, by the side each is above now.
[[nodiscard]] std::vector<Face> matching_after(const NCube& cube, int quarters) {
    std::vector<Face> sides;
    for (const Face side : kSides) {
        if (colour(cube, top_edge(cube, side).at(1)) ==
            solver::canonical_color(after_top_turns(side, quarters))) {
            sides.push_back(side);
        }
    }
    return sides;
}

// How good a set of matching edges is to have: all four, two next to each other,
// two opposite.
[[nodiscard]] int rank_of(const std::vector<Face>& matching) {
    if (matching.size() == 4) {
        return 3;
    }
    if (matching.size() != 2) {
        return 0;
    }
    return matching.at(1) == opposite(matching.at(0)) ? 1 : 2;
}

[[nodiscard]] Step match_step(const NCube& cube) {
    std::vector<Face> best;
    int quarters = 0;
    for (const int turns : kTopTurns) {
        std::vector<Face> matching = matching_after(cube, turns);
        if (rank_of(matching) > rank_of(best)) {
            best = std::move(matching);
            quarters = turns;
        }
    }
    // A pair next to each other is held at the back and on the right. Any other
    // way, green stays in front.
    Face front = Face::F;
    if (rank_of(best) == 2) {
        for (const Face side : kSides) {
            if (std::ranges::all_of(best, [&](Face at) {
                    const Face then = after_top_turns(at, quarters);
                    return then == opposite(side) || then == right_of(side);
                })) {
                front = side;
            }
        }
    }
    std::vector<std::size_t> piece;
    for (const Face side : best) {
        const EdgeAt at = top_edge(cube, side);
        piece.insert(piece.end(), at.begin(), at.end());
    }
    if (quarters != 0) {
        return spin_top(quarters, front, std::move(piece), LessonId::MatchEdges);
    }
    return do_pattern({.pattern = Pattern::Fish, .front = front}, std::move(piece),
                      LessonId::MatchEdges);
}

// --- Putting the corners in their places ------------------------------------

// The top corners that would be in their places after `quarters` turns of the
// top, by the side each is at the front right of now.
[[nodiscard]] std::vector<Face> placed_after(const NCube& cube, int quarters) {
    std::vector<Face> sides;
    for (const Face side : kSides) {
        if (belongs_at(top_corner(cube, side), cube,
                       top_corner(cube, after_top_turns(side, quarters)))) {
            sides.push_back(side);
        }
    }
    return sides;
}

// A 3x3: the edges say where the top is, so it is not spun. A corner that is in
// its place is held at the front right; with none, the Chase from any side.
[[nodiscard]] Step place3_step(const NCube& cube) {
    const std::vector<Face> placed = placed_after(cube, 0);
    if (placed.empty()) {
        return do_pattern({.pattern = Pattern::Chase, .front = Face::F}, {},
                          LessonId::PlaceCorners3);
    }
    const Face front = placed.front();
    return do_pattern({.pattern = Pattern::Chase, .front = front},
                      stickers_of(top_corner(cube, front)), LessonId::PlaceCorners3);
}

// A 2x2: spin the top until all are in their places, or exactly one is. If it
// can't be got to exactly one, the Chase once.
[[nodiscard]] Step place2_step(const NCube& cube) {
    for (const int quarters : kTopTurns) {
        if (placed_after(cube, quarters).size() == 4) {
            return spin_top(quarters, Face::F, top_corner_stickers(cube), LessonId::PlaceCorners2);
        }
    }
    for (const int quarters : kTopTurns) {
        const std::vector<Face> placed = placed_after(cube, quarters);
        if (placed.size() != 1) {
            continue;
        }
        const Face front = after_top_turns(placed.front(), quarters);
        std::vector<std::size_t> piece = stickers_of(top_corner(cube, placed.front()));
        if (quarters != 0) {
            return spin_top(quarters, front, std::move(piece), LessonId::PlaceCorners2);
        }
        return do_pattern({.pattern = Pattern::Chase, .front = front}, std::move(piece),
                          LessonId::PlaceCorners2);
    }
    return do_pattern({.pattern = Pattern::Chase, .front = Face::F}, {}, LessonId::PlaceCorners2);
}

// --- The Twist ----------------------------------------------------------------

// The lower layers whole, and the top pieces in their places up to a turn of the
// top, whichever way up the corners are.
[[nodiscard]] bool placed_but_for_twists(const NCube& cube) {
    const nxn::Geometry& geometry = cube.geometry();
    for (std::size_t i = 0; i < cube.facelets().size(); ++i) {
        const nxn::Position at = geometry.position(i);
        const bool top_layer = at.face == Face::U || (at.face != Face::D && at.row == 0);
        if (!top_layer && colour(cube, i) != side_colour(cube, i)) {
            return false;
        }
    }
    const bool has_edges = cube.size() == 3;
    if (has_edges && yellow_up(cube).size() != 4) {
        return false;
    }
    return std::ranges::any_of(kTopTurns, [&](int quarters) {
        return placed_after(cube, quarters).size() == 4 &&
               (!has_edges || matching_after(cube, quarters).size() == 4);
    });
}

[[nodiscard]] bool yellow_on_top(const NCube& cube, Face side) {
    return colour(cube, top_corner(cube, side).at(0)) == Color::Yellow;
}

[[nodiscard]] LessonId twist_lesson(const NCube& cube) {
    return cube.size() == 2 ? LessonId::TwistCorners2 : LessonId::TwistCorners3;
}

// --- The cube turned round during the Twist ---------------------------------

// Every corner between its own colours, whichever way round it is, the top ones
// up to a turn of the top.
[[nodiscard]] bool corners_in_place(const NCube& cube) {
    return std::ranges::all_of(kSides,
                               [&](Face side) {
                                   const CornerAt at = bottom_corner(cube, side);
                                   return belongs_at(at, cube, at);
                               }) &&
           std::ranges::any_of(
               kTopTurns, [&](int quarters) { return placed_after(cube, quarters).size() == 4; });
}

// Whether the cube is as it could have been when it was first turned round: part
// way through the Twist, in the ordinary way, with a corner just done. On a 3x3
// the cube may also have been turned round part way through that corner, an odd
// number of Twists done: the edges leave no doubt there. A 2x2 is only corners,
// and allowing it would take four times as many other cubes for this one.
[[nodiscard]] bool could_be_turned_from(const NCube& cube) {
    const std::optional<Twisting> first = twisting(cube);
    return first && (cube.size() == 3 || first->twists % 2 == 0);
}

// Takes back the Twists made with `sides` sides in front, the latest first,
// looking for the cube as it was when first turned round. A side that was turned
// away from later was left with its corner done, so an even number of Twists
// were made with it; the latest may be part way through one. Of the answers for
// the latest side, the one that leaves the fewest Twists to do.
[[nodiscard]] std::optional<Twisting> take_back(const NCube& cube, int sides,
                                                std::optional<Face> turned_to, bool latest) {
    std::optional<Twisting> best;
    for (const Face front : kSides) {
        // Turning the cube round brings a different side to the front.
        if (front == turned_to) {
            continue;
        }
        const std::vector<Move> undo = undo_pattern_moves(Pattern::Twist, front);
        NCube earlier = cube;
        for (int twists = 1; twists < 6; ++twists) {
            turn_by(earlier, undo);
            if ((!latest && twists % 2 != 0) || (best && twists <= best->twists)) {
                continue;
            }
            const bool found = sides == 1 ? could_be_turned_from(earlier)
                                          : take_back(earlier, sides - 1, front, false).has_value();
            if (!found) {
                continue;
            }
            best = Twisting{.front = front, .twists = twists};
            if (!latest) {
                return best;
            }
        }
    }
    return best;
}

}  // namespace

bool made(const NCube& cube, LessonId lesson) {
    switch (lesson) {
        case LessonId::Meet3:
        case LessonId::Meet2:
            return true;
        case LessonId::Daisy:
        case LessonId::WhiteCross:
        case LessonId::WhiteSide2:
            return pieces_left(cube, lesson) == 0;
        case LessonId::WhiteCorners:
            return made(cube, LessonId::WhiteCross) && pieces_left(cube, lesson) == 0;
        case LessonId::MiddleLayer:
            return made(cube, LessonId::WhiteCorners) && pieces_left(cube, lesson) == 0;
        case LessonId::YellowCross:
            return made(cube, LessonId::MiddleLayer) && pieces_left(cube, lesson) == 0;
        case LessonId::MatchEdges:
            return made(cube, LessonId::YellowCross) && pieces_left(cube, lesson) == 0;
        case LessonId::PlaceCorners3:
            return made(cube, LessonId::MatchEdges) && pieces_left(cube, lesson) == 0;
        case LessonId::PlaceCorners2:
            return made(cube, LessonId::WhiteSide2) && pieces_left(cube, lesson) == 0;
        case LessonId::TwistCorners3:
        case LessonId::TwistCorners2:
            return all_home(cube);
    }
    return false;
}

bool petals_held(const NCube& cube) {
    return strayed_petals(cube) == 0;
}

int strayed_petals(const NCube& cube) {
    return count_of(cube, Petal::Astray);
}

Step bring_back_petal(const NCube& cube) {
    return daisy_step(cube, true);
}

int pieces_left(const NCube& cube, LessonId lesson) {
    const auto sides_where = [](auto&& wrong) {
        return static_cast<int>(std::ranges::count_if(kSides, wrong));
    };
    switch (lesson) {
        case LessonId::Meet3:
        case LessonId::Meet2:
            return 0;
        case LessonId::Daisy:
            return count_of(cube, Petal::Under) + count_of(cube, Petal::Astray);
        case LessonId::WhiteCross:
            return 4 - count_of(cube, Petal::Home);
        case LessonId::WhiteCorners:
        case LessonId::WhiteSide2:
            return sides_where(
                [&](Face side) { return !is_home(cube, bottom_corner(cube, side)); });
        case LessonId::MiddleLayer:
            return sides_where([&](Face side) { return !is_home(cube, middle_edge(cube, side)); });
        case LessonId::YellowCross:
            return 4 - static_cast<int>(yellow_up(cube).size());
        case LessonId::MatchEdges:
            return 4 - static_cast<int>(matching_after(cube, 0).size());
        case LessonId::PlaceCorners3:
        case LessonId::PlaceCorners2:
            return 4 - static_cast<int>(placed_after(cube, 0).size());
        case LessonId::TwistCorners3:
        case LessonId::TwistCorners2:
            return corners_left_to_twist(cube);
    }
    return 0;
}

Step step_towards(const NCube& cube, LessonId lesson) {
    switch (lesson) {
        case LessonId::Daisy:
            return daisy_step(cube, false);
        case LessonId::WhiteCross:
            return cross_step(cube);
        case LessonId::WhiteCorners:
        case LessonId::WhiteSide2:
            return corners_step(cube, lesson);
        case LessonId::MiddleLayer:
            return middle_step(cube);
        case LessonId::YellowCross:
            return yellow_cross_step(cube);
        case LessonId::MatchEdges:
            return match_step(cube);
        case LessonId::PlaceCorners3:
            return place3_step(cube);
        case LessonId::PlaceCorners2:
            return place2_step(cube);
        case LessonId::Meet3:
        case LessonId::Meet2:
        case LessonId::TwistCorners3:  // by twist_step()
        case LessonId::TwistCorners2:
            break;
    }
    return {};
}

std::optional<Twisting> twisting(const NCube& cube) {
    if (placed_but_for_twists(cube)) {
        return Twisting{};
    }
    for (const Face front : kSides) {
        // The Twist leaves one bottom corner alone, the front left one.
        if (!is_home(cube, bottom_corner(cube, left_of(front)))) {
            continue;
        }
        const std::vector<Move> undo = undo_pattern_moves(Pattern::Twist, front);
        NCube earlier = cube;
        for (int twists = 1; twists < 6; ++twists) {
            turn_by(earlier, undo);
            if (placed_but_for_twists(earlier)) {
                return Twisting{.front = front, .twists = twists};
            }
        }
    }
    return std::nullopt;
}

int corners_left_to_twist(const NCube& cube) {
    const auto twisted =
        std::ranges::count_if(kSides, [&](Face side) { return !yellow_on_top(cube, side); });
    if (twisted != 0) {
        return static_cast<int>(twisted);
    }
    // Only the last spin of the top is left.
    return static_cast<int>(std::ranges::count_if(
        kSides, [&](Face side) { return !is_home(cube, top_corner(cube, side)); }));
}

Step twist_step(const NCube& cube, const Twisting& at) {
    const LessonId lesson = twist_lesson(cube);
    // With Twists part done the same side stays in front. With the lower layers
    // whole any side will do, and green it is.
    const Face front = at.twists == 0 ? Face::F : at.front;
    if (!yellow_on_top(cube, front)) {
        // Until yellow is on top: two or four goes from the start, fewer when
        // some are already done.
        const std::vector<Move> twist = pattern_moves(Pattern::Twist, front);
        NCube after = cube;
        for (int times = 1; times <= 6; ++times) {
            turn_by(after, twist);
            if (yellow_on_top(after, front)) {
                return do_pattern({.pattern = Pattern::Twist, .front = front, .times = times},
                                  stickers_of(top_corner(cube, front)), lesson);
            }
        }
    }
    // Spin only the top to fetch the next twisted corner.
    for (const int quarters : kTopTurns | std::views::drop(1)) {
        for (const Face side : kSides) {
            if (after_top_turns(side, quarters) == front && !yellow_on_top(cube, side)) {
                return spin_top(quarters, front, stickers_of(top_corner(cube, side)), lesson);
            }
        }
    }
    // All the right way up: spin the top to finish.
    for (const int quarters : kTopTurns | std::views::drop(1)) {
        if (all_home(top_turned(cube, quarters))) {
            return spin_top(quarters, front, top_corner_stickers(cube), lesson);
        }
    }
    return {};
}

bool may_have_been_turned_round(const NCube& cube) {
    if (cube.size() == 3 &&
        (yellow_up(cube).size() != 4 || std::ranges::none_of(kTopTurns, [&](int quarters) {
             return matching_after(cube, quarters).size() == 4;
         }))) {
        return false;
    }
    if (corners_in_place(cube)) {
        return true;
    }
    // An even number of Twists leaves every corner where it was; an odd number
    // swaps some, and one more with the same side in front swaps them back. The
    // latest side can have an odd number, and on a 3x3 the first one too.
    return std::ranges::any_of(kSides, [&](Face one) {
        const NCube once = turned(cube, pattern_moves(Pattern::Twist, one));
        return corners_in_place(once) ||
               (cube.size() == 3 && std::ranges::any_of(kSides, [&](Face other) {
                    return other != one &&
                           corners_in_place(turned(once, pattern_moves(Pattern::Twist, other)));
                }));
    });
}

std::optional<Twisting> turned_round(const NCube& cube, int times) {
    return take_back(cube, times, std::nullopt, true);
}

Step turn_back_step(const NCube& cube, const Twisting& since) {
    Step step =
        do_pattern({.pattern = Pattern::Twist, .front = since.front, .times = 6 - since.twists},
                   stickers_of(top_corner(cube, since.front)), twist_lesson(cube));
    step.turned_whole_cube = true;
    return step;
}

}  // namespace cube::teach::detail
