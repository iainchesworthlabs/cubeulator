// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once

// Teaching mode's engine (docs/design/teaching): the courses and their lessons,
// whether a cube has what a lesson makes, the next thing to do towards it, and a
// position to practise it on. No Qt and no wording: the app turns these into
// words. The method, and every case it meets, is in
// docs/design/teaching/lessons.md.
//
// These declarations are the interface the packages of
// docs/design/teaching/plan.md are built against; a package that needs one
// changed asks the coordinator.
//
// THE CUBE, AND HOW IT IS HELD
//
// Facelet numbers and moves, going in and coming out, are always those of the
// NCube passed in, however it happens to be oriented: apply a Step's turns to
// that cube and it is the cube the learner now has.
//
// How the learner holds it is two sides of that cube: Step::up on top and
// Step::front towards them (a solver::Hold). On a 3x3 the centres say which side
// is up (yellow); a scanned one is always in solver::Cube::solved()'s frame, so
// `up` is U. A 2x2 has no centres, and a scan hands it over with whichever side
// was shown first on top, so the engine chooses: white underneath, matched to
// the most white corners that are already together (of equal groups, the one
// with the white, green and orange corner). `up` is then often not U, and `up`
// and `front` must both be honoured. The choice is of a way to hold the physical
// cube: it does not depend on how the scan happened to see it.
//
// A pattern is named for the learner's hold: its "R" is the side on their right,
// which in `turns` is whichever side of the cube that is.
//
// WHAT EACH LESSON MAKES
//
// Each lesson includes the ones before it, with two exceptions:
//  - The daisy is taken apart to make the white cross. A cube with the cross has
//    done the daisy, and later lessons do not ask for it.
//  - Part way through the last lesson (the Twist) the lower layers look broken.
//    A cube like that, any number of whole Twists into the lesson, is judged as
//    part way through it, and the step keeps the same side in front. This is so
//    only when the lesson asked about is the Twist lesson; asked about an
//    earlier one, the same cube is taken as it looks. A cube stopped in the
//    middle of one Twist is not recognised, and is reported as broken.
// The two "Meet" lessons make nothing: every cube has done them.
//
// THE WHOLE CUBE TURNED ROUND
//
// The Twist lesson's common slip is turning the whole cube to reach the next
// corner, instead of only the top, and twisting on. Asked about the Twist lesson,
// both functions recognise it, up to three times in one go, from any side, and
// at whatever point the learner then asks. A 3x3 is recognised even when it was
// turned before the corner in hand was finished; a 2x2 only when it was turned
// between corners.
//
// The screens know by Report::turned_whole_cube and Step::turned_whole_cube. It
// is not EarlierBroken: the verdict stays Nearly. Each step so marked is the
// Twist, with one side in front, as many times as it takes to undo what was
// twisted from that side; there are three such steps at most, one after another.
// After the last the lesson carries on as usual, only the top being spun.
//
// The cube is all there is to go on, so a cube that got that way otherwise is
// taken for the slip too. For a 3x3 that all but never happens. A 2x2 is only
// corners, and about one scrambled one in ninety looks like it, as does one with
// every corner in its place but some of them twisted. Following the steps solves
// those as well. A single wrong turn during the lesson is not taken for it.
//
// WHEN AN EARLIER LESSON IS UNDONE
//
// check() says EarlierBroken and names the first lesson that is not made.
// next_step() does not fail: it gives the next step towards that earliest
// lesson, so that following it again and again repairs the cube in order and
// then does the lesson asked for. To take a learner to the start of a lesson,
// follow next_step() while check() says EarlierBroken.
//
// Both look at the cube afresh each time and remember nothing. Ask again only
// when all of a step's turns have been made: in the middle of a pattern the cube
// looks broken.
//
// Both functions fail with invalid_cube_state when the cube is the wrong size
// for the lesson's course or its stickers are no cube's, and unsolvable_state
// when a corner is twisted, an edge flipped or two pieces swapped.

#include <cube/error.hpp>
#include <cube/nxn/cube.hpp>
#include <cube/solver/cube.hpp>

#include <cstddef>
#include <cstdint>
#include <optional>
#include <span>
#include <vector>

namespace cube::teach {

enum class CourseId : std::uint8_t { Cube3, Cube2 };

// In the order they are taught, the 3x3's then the 2x2's.
enum class LessonId : std::uint8_t {
    Meet3,
    Daisy,
    WhiteCross,
    WhiteCorners,
    MiddleLayer,
    YellowCross,
    MatchEdges,
    PlaceCorners3,
    TwistCorners3,
    Meet2,
    WhiteSide2,
    PlaceCorners2,
    TwistCorners2,
};

// The values of LessonId run from 0 to one less than this.
inline constexpr std::size_t kLessonCount = 13;

// The lessons of `course`, in the order they are taught.
[[nodiscard]] std::span<const LessonId> lessons_of(CourseId course) noexcept;
// The course `lesson` is part of.
[[nodiscard]] CourseId course_of(LessonId lesson) noexcept;
// The side length of the cube `course` is about: 3 or 2.
[[nodiscard]] int cube_size(CourseId course) noexcept;

// The move patterns the learner is given to remember (lessons.md, "The six
// patterns"; the Slide has a mirror image, hence seven).
enum class Pattern : std::uint8_t { Lift, SlideRight, SlideLeft, Door, Fish, Chase, Twist };

// The `{}` on members of the structs below is not redundant: it lets a
// designated initialiser leave them out, which GCC otherwise rejects.
// NOLINTBEGIN(readability-redundant-member-init)

// How far a cube has got with a lesson.
struct Report {
    enum class Verdict : std::uint8_t { Done, Nearly, EarlierBroken };
    Verdict verdict{};
    // The lesson itself when Nearly or Done. When EarlierBroken, the first
    // lesson that is not made.
    LessonId first_undone{};
    // How many pieces `first_undone` is short of: 0 when Done, at least 1
    // otherwise. Pieces are the lesson's own: white edges (daisy, white cross),
    // white corners, middle edges, top edges, or top corners. In the Twist
    // lesson, the corners without yellow on top; when only the last spin of the
    // top is left, all 4. After the whole cube was turned they say less, the
    // lower layers being out too.
    int pieces_left = 0;
    // To light up, numbered as nxn::NCube numbers them: next_step()'s piece.
    // Empty when Done, and when no one piece matters (no top corner is in its
    // place).
    std::vector<std::size_t> facelets{};
    // A piece of `first_undone` is where such a piece goes, but wrong, and has
    // to be taken out before it can go back: a petal dropped under the wrong
    // centre, a white corner or middle edge stuck in the wrong place or the
    // wrong way round. True only when that is the next thing to do.
    bool misplaced = false;
    // Twist lessons only: the whole cube was turned round during the lesson,
    // instead of only its top, and twisted on. Nothing is lost; next_step() puts
    // it right. For "You turned the whole cube. Only the top moves." See "The
    // whole cube turned round" above.
    bool turned_whole_cube = false;
};
[[nodiscard]] Result<Report> check(const nxn::NCube& cube, LessonId lesson);

// The next thing to do towards a lesson: one piece's worth. After the white
// cross it is either turns of the top only (`pattern` empty) or one pattern,
// done as many times in a row as it takes. For the daisy and the cross it is a
// few free turns.
//
// When the lesson and all before it are made there is nothing to do: `turns` is
// empty (as it always is for a "Meet" lesson), `lesson` is the one asked about
// and `up` and `front` are still how to hold the cube.
struct Step {
    // The piece to work on, where it is now. For the yellow cross, the yellow
    // stickers that make the shape on top, centre included. For the matching
    // edges, the ones that match. Empty when no one piece matters.
    std::vector<std::size_t> piece{};
    std::optional<Pattern> pattern{};   // empty for free turns and top turns
    solver::Face front{};               // the side held towards the learner; yellow stays up
    std::vector<solver::Move> turns{};  // in the cube's own frame, ready to follow
    // The side held on top. See "The cube, and how it is held" above.
    solver::Face up = solver::Face::U;
    // The lesson whose method this step is, and so whose words fit it: the one
    // asked about, or an earlier one that has come undone. The daisy when a
    // white edge has to be brought back up for the cross.
    LessonId lesson{};
    // This step takes a stuck piece out (Report::misplaced).
    bool takes_out = false;
    // This step puts right a turn of the whole cube
    // (Report::turned_whole_cube): `pattern` is the Twist, to be done
    // turns.size() / 4 times with `front` towards the learner, who may have to
    // turn the cube to get it there. False again once it is put right.
    bool turned_whole_cube = false;
};
[[nodiscard]] Result<Step> next_step(const nxn::NCube& cube, LessonId lesson);

// One situation to practise a lesson on: a few turns from a solved cube, after
// which every earlier lesson is made and this one is not. `start` is
// nxn::NCube::solved() turned by `setup_from_solved`.
//
// Following next_step(cube, lesson) until it has no turns leaves the cube solved
// again. The daisy is the exception, a solved cube having none: it is left with
// the daisy made, and following next_step for the white cross then solves it.
//
// The same seed gives the same drill, and seeds that follow one another give
// different ones. Fails with no_solution for a "Meet" lesson, which has nothing
// to practise.
struct Drill {
    nxn::NCube start;
    std::vector<solver::Move> setup_from_solved{};
};
[[nodiscard]] Result<Drill> make_drill(LessonId lesson, std::uint32_t seed);

// What a lesson makes, to be shown before it is tried: a cube that has it, and
// the stickers that matter on it. The rest are shown grey. A lesson that makes
// nothing (the two "Meet" lessons) matters in every sticker. The cube is held
// with U on top and F in front. For "corners in their places" two of the top
// corners are shown twisted, which the lesson allows.
struct Goal {
    nxn::NCube cube;
    std::vector<std::size_t> facelets{};  // numbered as nxn::NCube numbers them
};
[[nodiscard]] Goal goal(LessonId lesson);

// NOLINTEND(readability-redundant-member-init)

}  // namespace cube::teach
