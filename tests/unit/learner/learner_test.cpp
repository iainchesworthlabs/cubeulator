// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
// The learner records and the text they are kept as (cube/learner/learner.hpp).
#include <cube/learner/learner.hpp>

#include <catch2/catch_test_macros.hpp>
#include <catch2/generators/catch_generators.hpp>

#include <cstdint>
#include <string>
#include <string_view>
#include <vector>

using cube::CubeError;
using cube::teach::Learner;
using cube::teach::LessonId;
using cube::teach::read_learners;
using cube::teach::tidy_name;
using cube::teach::write_learners;

namespace {

// A short constant string in a test: building it cannot fail in practice.
// NOLINTNEXTLINE(bugprone-throwing-static-initialization)
const std::string kHeader = "cubeulator-learners 1\n";

// `text` repeated `times` times.
[[nodiscard]] std::string repeated(std::string_view text, std::size_t times) {
    std::string out;
    for (std::size_t i = 0; i < times; ++i) {
        out += text;
    }
    return out;
}

}  // namespace

TEST_CASE("a new learner has ticked nothing and starts at the first lesson", "[learner]") {
    const Learner learner;
    CHECK(learner.ticked == 0);
    CHECK(learner.last == LessonId::Meet3);
    CHECK(learner.name.empty());
    CHECK_FALSE(learner.read_aloud);
}

TEST_CASE("the records are written a line to a person", "[learner]") {
    const std::vector<Learner> learners{
        {.id = 1},
        {
            .id = 4,
            .picture = 11,
            .name = "Sam",
            .ticked = 0b1011,
            .last = LessonId::TwistCorners2,
            .read_aloud = true,
        },
    };
    CHECK(write_learners(learners) == kHeader + "1\t0\t0\t0\t0\t\n4\t11\t11\t12\t1\tSam\n");
}

TEST_CASE("what is written reads back as it was", "[learner]") {
    const std::vector<Learner> learners{
        {.id = 7, .picture = 3, .ticked = 0xFFFFFFFFU, .last = LessonId::MiddleLayer},
        {.id = 2, .picture = 1, .name = "Zo\xc3\xab", .ticked = 1, .read_aloud = true},
        {.id = 4294967295U, .name = "\xd7\xa0\xd7\x95\xd7\xa2\xd7\x94 \xf0\x9f\x90\x99"},
    };
    const auto read = read_learners(write_learners(learners));
    REQUIRE(read.has_value());
    CHECK(*read == learners);
}

TEST_CASE("no one at all is a record too", "[learner]") {
    CHECK(write_learners({}) == kHeader);
    const auto read = read_learners(kHeader);
    REQUIRE(read.has_value());
    CHECK(read->empty());
}

TEST_CASE("lines may end the way Windows ends them", "[learner]") {
    const auto read = read_learners("cubeulator-learners 1\r\n3\t2\t1\t1\t0\tAl\r\n");
    REQUIRE(read.has_value());
    CHECK(*read ==
          std::vector<Learner>{
              {.id = 3, .picture = 2, .name = "Al", .ticked = 1, .last = LessonId::Daisy}});
}

TEST_CASE("text that is not records is refused", "[learner]") {
    const std::string text =
        GENERATE(std::string{}, std::string{"this is not a learner record\n"},
                 // Not this version of the format.
                 std::string{"cubeulator-learners 2\n"}, std::string{"cubeulator-learners 1"},
                 // Cut short: no newline after the last line.
                 kHeader + "1\t0\t0\t0\t0\t",
                 // Too few fields, and an empty line.
                 kHeader + "1\t0\t0\t0\t0\n", kHeader + "\n",
                 // A tab in the name makes a field too many.
                 kHeader + "1\t0\t0\t0\t0\ta\tb\n",
                 // No id, the same id twice, and ids that are not one.
                 kHeader + "0\t0\t0\t0\t0\t\n", kHeader + "1\t0\t0\t0\t0\t\n1\t1\t0\t0\t0\t\n",
                 kHeader + "-1\t0\t0\t0\t0\t\n", kHeader + "4294967296\t0\t0\t0\t0\t\n",
                 kHeader + " 1\t0\t0\t0\t0\t\n", kHeader + "1x\t0\t0\t0\t0\t\n",
                 // A picture, a lesson and a switch there is none of.
                 kHeader + "1\t12\t0\t0\t0\t\n", kHeader + "1\t0\t0\t13\t0\t\n",
                 kHeader + "1\t0\t0\t0\t2\t\n", kHeader + "1\t0\t\t0\t0\t\n",
                 // Names: too long, with a control character, and not UTF-8 (a stray byte, a
                 // character cut short, one written longer than it needs, and half of a pair).
                 kHeader + "1\t0\t0\t0\t0\t" + std::string(21, 'a') + "\n",
                 kHeader + "1\t0\t0\t0\t0\ta\x01\n", kHeader + "1\t0\t0\t0\t0\t\xc2\x85\n",
                 kHeader + "1\t0\t0\t0\t0\t\xff\n", kHeader + "1\t0\t0\t0\t0\t\xe2\x82\n",
                 kHeader + "1\t0\t0\t0\t0\t\xc0\xaf\n", kHeader + "1\t0\t0\t0\t0\t\xed\xa0\x80\n");
    CAPTURE(text);
    const auto read = read_learners(text);
    REQUIRE_FALSE(read.has_value());
    CHECK(read.error() == CubeError::invalid_learner_records);
}

TEST_CASE("a name has twenty characters, however many bytes they take", "[learner]") {
    // U+1F419, four bytes.
    const std::string twenty = repeated("\xf0\x9f\x90\x99", 20);
    const std::string row = kHeader + "1\t0\t0\t0\t0\t";
    const std::string fits = row + twenty + "\n";
    const std::string too_long = row + twenty + "a\n";
    CHECK(read_learners(fits).has_value());
    CHECK_FALSE(read_learners(too_long).has_value());
    CHECK(tidy_name(twenty + "abc") == twenty);
}

TEST_CASE("a name is tidied before it is kept", "[learner]") {
    CHECK(tidy_name("").empty());
    CHECK(tidy_name("Sam") == "Sam");
    CHECK(tidy_name("  Sam Lee  ") == "Sam Lee");
    CHECK(tidy_name("   ").empty());
    // Control characters and bytes that are no character go.
    CHECK(tidy_name("S\ta\nm\x7f") == "Sam");
    CHECK(tidy_name("S\xff"
                    "am\xe2\x82") == "Sam");
    // The cut is at twenty characters, and does not leave a space at the end.
    CHECK(tidy_name(std::string(25, 'a')) == std::string(20, 'a'));
    CHECK(tidy_name(std::string(19, 'a') + " b") == std::string(19, 'a'));
}

TEST_CASE("what cannot be kept is put right as it is written", "[learner]") {
    const std::vector<Learner> learners{
        {.id = 0, .name = "nobody"},
        {
            .id = 1,
            .picture = 200,
            .name = " Sam\t" + std::string(30, 'a'),
            .last = static_cast<LessonId>(99),
        },
        {.id = 1, .name = "the same id"},
    };
    const auto read = read_learners(write_learners(learners));
    REQUIRE(read.has_value());
    CHECK(*read == std::vector<Learner>{{.id = 1, .name = "Sam" + std::string(17, 'a')}});
}

TEST_CASE("a device keeps no more than its limit of people", "[learner]") {
    std::vector<Learner> many;
    for (std::uint32_t id = 1; id <= cube::teach::kLearnerLimit + 3; ++id) {
        many.push_back({.id = id});
    }
    const std::string written = write_learners(many);
    const auto read = read_learners(written);
    REQUIRE(read.has_value());
    CHECK(read->size() == cube::teach::kLearnerLimit);

    CHECK_FALSE(read_learners(written + "99\t0\t0\t0\t0\t\n").has_value());
}
