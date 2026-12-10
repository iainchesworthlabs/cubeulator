// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
#include <cube/teach/teach.hpp>

namespace cube::teach {

// A stub until package P1 writes it: there is no next step.
Result<Step> next_step(const nxn::NCube& /*cube*/, LessonId /*lesson*/) {
    return std::unexpected(CubeError::no_solution);
}

}  // namespace cube::teach
