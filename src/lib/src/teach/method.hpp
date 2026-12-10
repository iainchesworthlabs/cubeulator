// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once

// The method of docs/design/teaching/lessons.md, one lesson at a time, private
// to the teaching engine. Every cube here is in model.hpp's frame, and so is
// every Step: `up` is U.

#include "model.hpp"

#include <optional>

namespace cube::teach::detail {

// Whether the cube has what `lesson` makes, as it stands. Each includes the
// lessons before it, but for the daisy, which the white cross takes apart.
[[nodiscard]] bool made(const NCube& cube, LessonId lesson);

// Whether the daisy still holds under a white cross being made: every white
// edge is a petal, or is underneath with white facing down.
[[nodiscard]] bool petals_held(const NCube& cube);

// How many pieces `lesson` is short of, and the next thing to do about it. Both
// take it that the lessons before it are made, and that this one is not.
[[nodiscard]] int pieces_left(const NCube& cube, LessonId lesson);
[[nodiscard]] Step step_towards(const NCube& cube, LessonId lesson);

// A white edge has strayed from the daisy while the cross is being made: how
// many, and bringing one back up.
[[nodiscard]] int strayed_petals(const NCube& cube);
[[nodiscard]] Step bring_back_petal(const NCube& cube);

// Part way through the last lesson: the side that has been kept in front, and
// how many Twists have been done, counted round to 0 at six. None done is any
// cube whose lower layers are whole and whose top pieces are in their places, up
// to a turn of the top.
struct Twisting {
    Face front = Face::F;
    int twists = 0;
};
// Empty when the cube is not part way through the Twist.
[[nodiscard]] std::optional<Twisting> twisting(const NCube& cube);
[[nodiscard]] int corners_left_to_twist(const NCube& cube);
// The cube is twisting() so, and is not solved.
[[nodiscard]] Step twist_step(const NCube& cube, const Twisting& at);

}  // namespace cube::teach::detail
