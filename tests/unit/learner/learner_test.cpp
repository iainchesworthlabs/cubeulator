// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
// The learner records and the text they are kept as (cube/learner/learner.hpp).
#include <cube/learner/learner.hpp>

#include <catch2/catch_test_macros.hpp>

TEST_CASE("a new learner has ticked nothing and starts at the first lesson", "[learner]") {
    const cube::teach::Learner learner;
    CHECK(learner.ticked == 0);
    CHECK(learner.last == cube::teach::LessonId::Meet3);
    CHECK(learner.name.empty());
    CHECK_FALSE(learner.read_aloud);
}
