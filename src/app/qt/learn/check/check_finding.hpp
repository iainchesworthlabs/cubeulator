// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once

#include <cube/nxn/cube.hpp>
#include <cube/teach/teach.hpp>

#include <cstddef>
#include <optional>
#include <span>
#include <vector>

namespace cube::app {

// What a check found: in the cube the camera read, or in every cube its six
// sides could make, when they leave it open (a 2x2's often do: a solved one's
// fit four ways). It says only what all of those cubes agree on.
struct CheckFinding {
    cube::teach::Report::Verdict verdict{};
    // The lesson that is short: the lesson itself when Done or Nearly. Empty
    // when the cubes disagree about which earlier one came undone.
    std::optional<cube::teach::LessonId> short_of{};
    // How many pieces it is short of (cube::teach::Report::pieces_left). 0 when
    // Done, and when the cubes disagree.
    int pieces_left = 0;
    // A piece is in the wrong place and has to come out first.
    bool misplaced = false;
    // The Twist lesson with every top corner the right way up: only the top is
    // left to spin.
    bool spin_only = false;
    // The Twist lesson's common slip: the whole cube was turned round instead of
    // its top (cube::teach::Report::turned_whole_cube). There is then no count
    // of pieces: the lower layers are out too, and nothing is lost.
    bool turned_whole_cube = false;
    // The learner's cube held as the engine says to hold it: its top on U and
    // the side towards the learner on F. Empty when the cubes differ by more
    // than the way they are held, and then there is no one cube to show.
    std::optional<cube::nxn::NCube> held{};
    // The same cube as the camera had it, which is what the rest of the lesson
    // works from (LessonCamera).
    std::optional<cube::nxn::NCube> seen{};
    // The stickers of `held` to light up: what the lesson made when Done, and
    // the piece to work on otherwise. Empty when no one piece matters.
    std::vector<std::size_t> lit{};
};

// What `cubes` come to for `lesson`. Nothing when there are none, when one of
// them cannot be checked, or when they do not all get the same verdict.
[[nodiscard]] std::optional<CheckFinding> examine(std::span<const cube::nxn::NCube> cubes,
                                                  cube::teach::LessonId lesson);

// Whether `cubes`, as DirectScan::candidates() lists them, hold a cube nobody
// could be holding. It lists one only when the camera is not sure which colour is
// which - a 2x2's red and orange in poor light, say - and then examine() says
// nothing of any of them: the learner has to be asked to show their cube again.
[[nodiscard]] bool colours_look_alike(std::span<const cube::nxn::NCube> cubes,
                                      cube::teach::LessonId lesson);

}  // namespace cube::app
