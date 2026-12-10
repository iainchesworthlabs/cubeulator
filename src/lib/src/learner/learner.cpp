// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
#include <cube/learner/learner.hpp>

namespace cube::teach {

// Stubs until package P2 writes them: nothing is written, and nothing reads.
std::string write_learners(std::span<const Learner> /*learners*/) {
    return {};
}

Result<std::vector<Learner>> read_learners(std::string_view /*text*/) {
    return std::unexpected(CubeError::invalid_cube_state);
}

}  // namespace cube::teach
