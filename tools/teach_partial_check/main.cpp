// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
// cube_teach_partial_check: should teaching mode's "Check my cube" ask for only
// the sides a lesson needs? (docs/design/teaching, package P7.) A desktop
// instrument, never shipped.
//
//   cube_teach_partial_check sides [learners]     which sides each lesson's
//                                                 check has to see (2000
//                                                 made-up learners a lesson)
//   cube_teach_partial_check footage <session>... how well one side reads with
//                                                 colours already known, on
//                                                 recorded scans of a 3x3
#include "studies.hpp"

#include <fmt/format.h>

#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <exception>
#include <string_view>
#include <thread>
#include <vector>

namespace {

int usage() {
    fmt::print(
        "usage: cube_teach_partial_check sides [learners]\n"
        "       cube_teach_partial_check footage <session-dir>...\n");
    return 2;
}

}  // namespace

int main(int argc, char** argv) {
    try {
        const std::vector<std::string_view> arguments(argv + 1, argv + argc);
        if (arguments.empty()) {
            return usage();
        }
        if (arguments.front() == "sides") {
            const long learners = arguments.size() > 1 ? std::strtol(argv[2], nullptr, 10) : 2000L;
            if (learners <= 0) {
                return usage();
            }
            // Half the machine: other things are usually building.
            const unsigned threads = std::max(1U, std::thread::hardware_concurrency() / 2U);
            return partial_check::run_sides(static_cast<std::uint32_t>(learners), threads);
        }
        if (arguments.front() == "footage" && arguments.size() > 1) {
            return partial_check::run_footage({arguments.begin() + 1, arguments.end()});
        }
        return usage();
    } catch (const std::exception& error) {
        std::fputs(error.what(), stderr);
        return 1;
    }
}
