// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once

#include <cstdint>
#include <filesystem>
#include <vector>

namespace partial_check {

// Which sides each lesson's check has to see, over `learners` made-up learners
// a lesson. Returns non-zero if the model here and the teaching engine ever
// disagree about a whole cube.
int run_sides(std::uint32_t learners, unsigned threads);

// How well one side reads once the colours are known, from recorded scans of a
// real cube (docs/recording-format.md).
int run_footage(const std::vector<std::filesystem::path>& sessions);

}  // namespace partial_check
