// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
#include <cube/teach/teach.hpp>

namespace cube::teach {

// A stub until package P1 writes it: there is nothing to practise on.
Result<Drill> make_drill(LessonId /*lesson*/, std::uint32_t /*seed*/) {
    return std::unexpected(CubeError::no_solution);
}

}  // namespace cube::teach
