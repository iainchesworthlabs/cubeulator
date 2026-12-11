// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
#include <cube/teach/teach.hpp>

#include "standing.hpp"

#include <utility>

namespace cube::teach {

Result<Step> next_step(const nxn::NCube& cube, LessonId lesson) {
    Result<detail::Standing> standing = detail::standing_of(cube, lesson);
    if (!standing) {
        return std::unexpected(standing.error());
    }
    return std::move(standing->step);
}

}  // namespace cube::teach
