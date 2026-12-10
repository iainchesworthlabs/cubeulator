// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
// The learner records reader (cube::teach::read_learners) on any text: the file, or in a
// browser the setting, that teaching mode keeps each person's progress in. Records that read
// must write as text that reads back and writes the same.

#include <cube/learner/learner.hpp>

#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <string>
#include <string_view>

extern "C" int LLVMFuzzerTestOneInput(const std::uint8_t* data, std::size_t size) {
    const std::string_view text(reinterpret_cast<const char*>(data), size);
    const auto learners = cube::teach::read_learners(text);
    if (!learners) {
        return 0;
    }
    const std::string written = cube::teach::write_learners(*learners);
    const auto again = cube::teach::read_learners(written);
    if (!again || cube::teach::write_learners(*again) != written) {
        std::abort();
    }
    return 0;
}
