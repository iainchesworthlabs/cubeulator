// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once

// A learner's record - the whole of what teaching mode keeps about a person
// (docs/design/teaching/README.md, "Who's learning?") - and the text it is kept
// as. The reader is here, in cube::lib, and not with the app's store, so that it
// has a fuzz harness (src/lib/fuzz/fuzz_learners.cpp): harnesses cannot link Qt.
//
// The text is UTF-8, a line to a person under a line that says what it is:
//
//   cubeulator-learners 1
//   <id> <picture> <ticked> <last> <read aloud> <name>
//
// with a tab between the fields, a newline after every line (CRLF is read too),
// and numbers in decimal (read aloud is 0 or 1). The name is the last field and
// may be empty.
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
// The most people one device keeps.
inline constexpr std::size_t kLearnerLimit = 24;

struct Learner {
    std::uint32_t id = 0;
    std::uint8_t picture = 0;  // 0 to 11
    // So that a designated initialiser may leave it out, which GCC otherwise rejects.
    // NOLINTNEXTLINE(readability-redundant-member-init)
    std::string name{};        // may be empty; at most 20 characters
    std::uint32_t ticked = 0;  // one bit per LessonId
    LessonId last{};
    bool read_aloud = false;

    friend bool operator==(const Learner&, const Learner&) = default;
};

// `name` as it can be kept: no control characters and nothing that is not
// UTF-8, no spaces at either end, and the first kNameLimit characters of what is
// left (Unicode code points).
[[nodiscard]] std::string tidy_name(std::string_view name);

// The records as text. What cannot be kept is put right rather than refused, so
// that what this writes always reads: a name is tidied, a picture or lesson
// there is none of becomes the first, a record with no id of its own is left
// out, and so are any past kLearnerLimit.
[[nodiscard]] std::string write_learners(std::span<const Learner> learners);
// The records `text` holds, or CubeError::invalid_learner_records for text that
// is not all of them as write_learners writes them.
[[nodiscard]] Result<std::vector<Learner>> read_learners(std::string_view text);

}  // namespace cube::teach
