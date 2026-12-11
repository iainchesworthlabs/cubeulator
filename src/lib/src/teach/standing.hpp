// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once

// How a cube stands for a lesson, which is what check() and next_step() both
// report. Private to the teaching engine.

#include <cube/error.hpp>
#include <cube/nxn/cube.hpp>
#include <cube/teach/teach.hpp>

#include <optional>

namespace cube::teach::detail {

struct Standing {
    // The first lesson, up to the one asked about, that is not made. Empty when
    // they all are.
    // NOLINTNEXTLINE(readability-redundant-member-init): see teach.hpp
    std::optional<LessonId> undone{};
    int pieces_left = 0;
    // The next thing to do, in the frame of the cube that was asked about.
    Step step{};
};

// Fails as check() and next_step() do: the cube is the wrong size, or no cube a
// person could hold.
[[nodiscard]] Result<Standing> standing_of(const nxn::NCube& cube, LessonId lesson);

}  // namespace cube::teach::detail
