// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
#include "learn/check/check_finding.hpp"

#include <cube/nxn/geometry.hpp>
#include <cube/nxn/permutation.hpp>
#include <cube/solver/cube.hpp>

#include <algorithm>
#include <utility>

namespace cube::app {

namespace {

using cube::nxn::NCube;
using cube::solver::Face;
using cube::teach::LessonId;
using cube::teach::Report;

// The rotation of the whole cube that brings the side `up` to the top and
// `front` towards the learner.
[[nodiscard]] std::optional<cube::nxn::Permutation> turn_to_hold(int size, Face up, Face front) {
    const Result<NCube> solved = NCube::solved(size);
    if (!solved) {
        return std::nullopt;
    }
    const cube::nxn::Geometry& geometry = solved->geometry();
    for (std::size_t rotation = 0; rotation < geometry.rotations().size(); ++rotation) {
        NCube turned = *solved;
        turned.apply(geometry.rotation_permutation(rotation));
        // A solved cube's side is one colour, so one sticker names it.
        if (turned.at(Face::U, 0, 0) == solved->at(up, 0, 0) &&
            turned.at(Face::F, 0, 0) == solved->at(front, 0, 0)) {
            return geometry.rotation_permutation(rotation);
        }
    }
    return std::nullopt;
}

// Whether every corner on top shows the top's own colour. A 3x3's is its
// centre's; on a 2x2 the four only have to be alike.
[[nodiscard]] bool top_corners_face_up(const NCube& held) {
    const int last = held.size() - 1;
    const int middle = held.size() / 2;
    const auto colour =
        held.size() % 2 == 1 ? held.at(Face::U, middle, middle) : held.at(Face::U, 0, 0);
    return held.at(Face::U, 0, 0) == colour && held.at(Face::U, 0, last) == colour &&
           held.at(Face::U, last, 0) == colour && held.at(Face::U, last, last) == colour;
}

// What one cube comes to.
[[nodiscard]] std::optional<CheckFinding> examine_one(const NCube& cube, LessonId lesson) {
    const Result<Report> report = cube::teach::check(cube, lesson);
    if (!report) {
        return std::nullopt;
    }
    const Result<cube::teach::Step> step = cube::teach::next_step(cube, lesson);
    if (!step) {
        return std::nullopt;
    }
    const auto turn = turn_to_hold(cube.size(), step->up, step->front);
    if (!turn) {
        return std::nullopt;
    }
    NCube held = cube;
    held.apply(*turn);

    CheckFinding finding{.verdict = report->verdict,
                         .short_of = report->first_undone,
                         .pieces_left = report->turned_whole_cube ? 0 : report->pieces_left,
                         .misplaced = report->misplaced,
                         .turned_whole_cube = report->turned_whole_cube,
                         .held = held,
                         .seen = cube};
    if (report->verdict == Report::Verdict::Done) {
        // The goal is numbered as a cube held this way is.
        finding.lit = cube::teach::goal(lesson).facelets;
    } else {
        // The sticker at i after the turn is the one that was at turn[i].
        const cube::nxn::Permutation moved_to = cube::nxn::inverse(*turn);
        for (const std::size_t facelet : report->facelets) {
            finding.lit.push_back(moved_to.at(facelet));
        }
    }
    std::ranges::sort(finding.lit);
    finding.spin_only = (lesson == LessonId::TwistCorners3 || lesson == LessonId::TwistCorners2) &&
                        report->verdict == Report::Verdict::Nearly && !report->turned_whole_cube &&
                        top_corners_face_up(held);
    return finding;
}

}  // namespace

bool colours_look_alike(std::span<const NCube> cubes, LessonId lesson) {
    // The engine refuses a cube that no one could be holding.
    return std::ranges::any_of(
        cubes, [lesson](const NCube& cube) { return !cube::teach::check(cube, lesson); });
}

std::optional<CheckFinding> examine(std::span<const NCube> cubes, LessonId lesson) {
    std::optional<CheckFinding> all;
    for (const NCube& cube : cubes) {
        std::optional<CheckFinding> one = examine_one(cube, lesson);
        if (!one || (all && one->verdict != all->verdict)) {
            return std::nullopt;
        }
        if (!all) {
            all = std::move(one);
            continue;
        }
        if (all->short_of != one->short_of) {
            all->short_of.reset();
        }
        if (all->pieces_left != one->pieces_left) {
            all->pieces_left = 0;
        }
        all->misplaced = all->misplaced && one->misplaced;
        all->spin_only = all->spin_only && one->spin_only;
        all->turned_whole_cube = all->turned_whole_cube && one->turned_whole_cube;
        if (all->held != one->held || all->lit != one->lit) {
            all->held.reset();
            all->seen.reset();
            all->lit.clear();
        }
    }
    return all;
}

}  // namespace cube::app
