// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
#include <cube/teach/teach.hpp>

#include "standing.hpp"

#include <utility>

namespace cube::teach {

Result<Report> check(const nxn::NCube& cube, LessonId lesson) {
    Result<detail::Standing> standing = detail::standing_of(cube, lesson);
    if (!standing) {
        return std::unexpected(standing.error());
    }
    if (!standing->undone) {
        return Report{.verdict = Report::Verdict::Done, .first_undone = lesson};
    }
    return Report{.verdict = *standing->undone == lesson ? Report::Verdict::Nearly
                                                         : Report::Verdict::EarlierBroken,
                  .first_undone = *standing->undone,
                  .pieces_left = standing->pieces_left,
                  .facelets = std::move(standing->step.piece),
                  .misplaced = standing->step.takes_out,
                  .turned_whole_cube = standing->step.turned_whole_cube};
}

}  // namespace cube::teach
