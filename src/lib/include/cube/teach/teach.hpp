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

// How far a cube has got with a lesson.
struct Report {
    enum class Verdict : std::uint8_t { Done, Nearly, EarlierBroken };
    Verdict verdict{};
    LessonId first_undone{};  // the lesson itself when Nearly
    int pieces_left = 0;
    std::vector<std::size_t> facelets{};  // to light up, numbered as nxn::NCube numbers them
};
[[nodiscard]] Result<Report> check(const nxn::NCube& cube, LessonId lesson);

// The next thing to do towards a lesson.
struct Step {
    std::vector<std::size_t> piece{};   // the piece to work on
    std::optional<Pattern> pattern{};   // empty for free turns and top turns
    solver::Face front{};               // the side held towards the learner; yellow stays up
    std::vector<solver::Move> turns{};  // in the cube's own frame, ready to follow
};
[[nodiscard]] Result<Step> next_step(const nxn::NCube& cube, LessonId lesson);

// One situation to practise a lesson on.
struct Drill {
    nxn::NCube start;
    std::vector<solver::Move> setup_from_solved{};
};
[[nodiscard]] Result<Drill> make_drill(LessonId lesson, std::uint32_t seed);

// What a lesson makes, to be shown before it is tried: a cube that has it, and
// the stickers that matter on it. The rest are shown grey. A lesson that makes
// nothing (the two "Meet" lessons) matters in every sticker.
struct Goal {
    nxn::NCube cube;
    std::vector<std::size_t> facelets{};  // numbered as nxn::NCube numbers them
};
[[nodiscard]] Goal goal(LessonId lesson);

}  // namespace cube::teach
