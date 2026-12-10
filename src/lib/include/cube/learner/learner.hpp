// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once

// A learner's record - the whole of what teaching mode keeps about a person
// (docs/design/teaching/README.md, "Who's learning?") - and the text it is kept
// as. The reader is here, in cube::lib, and not with the app's store, so that it
// has a fuzz harness (src/lib/fuzz/fuzz_learners.cpp): harnesses cannot link Qt.
//
// Part of the interface in docs/design/teaching/plan.md; a package that needs it
// changed asks the coordinator.

#include <cube/error.hpp>
#include <cube/teach/teach.hpp>

#include <cstddef>
#include <cstdint>
#include <span>
#include <string>
#include <string_view>
#include <vector>

namespace cube::teach {

// The pictures a learner can choose from: Learner::picture is 0 to this less one.
inline constexpr std::uint8_t kPictureCount = 12;
// The most characters a name may have.
inline constexpr std::size_t kNameLimit = 20;

struct Learner {
    std::uint32_t id = 0;
    std::uint8_t picture = 0;  // 0 to 11
    std::string name{};        // may be empty; at most 20 characters
    std::uint32_t ticked = 0;  // one bit per LessonId
    LessonId last{};
    bool read_aloud = false;

    friend bool operator==(const Learner&, const Learner&) = default;
};

[[nodiscard]] std::string write_learners(std::span<const Learner> learners);
[[nodiscard]] Result<std::vector<Learner>> read_learners(std::string_view text);

}  // namespace cube::teach
