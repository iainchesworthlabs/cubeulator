// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
#include <cube/learner/learner.hpp>

#include <fmt/format.h>

#include <algorithm>
#include <array>
#include <charconv>
#include <limits>
#include <memory>
#include <optional>
#include <system_error>
#include <utility>

namespace cube::teach {

namespace {

// The first line, with the format's version.
constexpr std::string_view kHeader = "cubeulator-learners 1";
// The fields of a record's line, the name last.
constexpr std::size_t kFields = 6;

// The next line, taken off `text`, without its ending: a newline, or the two
// characters Windows ends a line with (a file that has been through a checkout
// or an editor there). Nothing for a line with no ending, which has been cut
// short.
[[nodiscard]] std::optional<std::string_view> take_line(std::string_view& text) noexcept {
    const std::size_t end = text.find('\n');
    if (end == std::string_view::npos) {
        return std::nullopt;
    }
    std::string_view line = text.substr(0, end);
    text.remove_prefix(end + 1);
    if (line.ends_with('\r')) {
        line.remove_suffix(1);
    }
    return line;
}

// One character of UTF-8 text: its code point, and how many bytes it takes. A
// length of 0 is bytes that are not UTF-8.
struct Character {
    char32_t code_point = 0;
    std::size_t length = 0;
};

[[nodiscard]] Character first_character(std::string_view text) noexcept {
    const auto lead = static_cast<unsigned char>(text.front());
    if (lead < 0x80U) {
        return {.code_point = static_cast<char32_t>(lead), .length = 1};
    }
    Character character;
    // A code point below this has a shorter form, which is the only one UTF-8 allows.
    char32_t smallest = 0;
    if (lead >= 0xC2U && lead <= 0xDFU) {
        character = {.code_point = static_cast<char32_t>(lead & 0x1FU), .length = 2};
        smallest = 0x80;
    } else if (lead >= 0xE0U && lead <= 0xEFU) {
        character = {.code_point = static_cast<char32_t>(lead & 0x0FU), .length = 3};
        smallest = 0x800;
    } else if (lead >= 0xF0U && lead <= 0xF4U) {
        character = {.code_point = static_cast<char32_t>(lead & 0x07U), .length = 4};
        smallest = 0x10000;
    } else {
        return {};
    }
    if (text.size() < character.length) {
        return {};
    }
    for (const char next : text.substr(1, character.length - 1)) {
        const auto byte = static_cast<unsigned char>(next);
        if ((byte & 0xC0U) != 0x80U) {
            return {};
        }
        character.code_point = (character.code_point << 6U) | static_cast<char32_t>(byte & 0x3FU);
    }
    const bool surrogate = character.code_point >= 0xD800 && character.code_point <= 0xDFFF;
    if (character.code_point < smallest || character.code_point > 0x10FFFF || surrogate) {
        return {};
    }
    return character;
}

[[nodiscard]] bool is_control(char32_t code_point) noexcept {
    return code_point < 0x20 || (code_point >= 0x7F && code_point <= 0x9F);
}

// Whether a record may hold `name`.
[[nodiscard]] bool is_name(std::string_view name) noexcept {
    std::size_t characters = 0;
    while (!name.empty()) {
        const Character next = first_character(name);
        if (next.length == 0 || is_control(next.code_point) || ++characters > kNameLimit) {
            return false;
        }
        name.remove_prefix(next.length);
    }
    return true;
}

// The whole of `field` as a number no bigger than `most`.
[[nodiscard]] std::optional<std::uint32_t> number(std::string_view field,
                                                  std::size_t most) noexcept {
    std::uint32_t value = 0;
    const char* const end = std::to_address(field.end());
    const auto [stop, error] = std::from_chars(std::to_address(field.begin()), end, value);
    if (error != std::errc{} || stop != end || value > most) {
        return std::nullopt;
    }
    return value;
}

// A record from its line, without the newline.
[[nodiscard]] std::optional<Learner> read_line(std::string_view line) {
    std::array<std::string_view, kFields> fields{};
    for (std::size_t i = 0; i + 1 < kFields; ++i) {
        const std::size_t tab = line.find('\t');
        if (tab == std::string_view::npos) {
            return std::nullopt;
        }
        fields.at(i) = line.substr(0, tab);
        line.remove_prefix(tab + 1);
    }
    // The name is what is left. A tab in it is a control character, and refused.
    fields.back() = line;

    constexpr auto kAny = std::numeric_limits<std::uint32_t>::max();
    const auto id = number(fields.at(0), kAny);
    const auto picture = number(fields.at(1), kPictureCount - 1);
    const auto ticked = number(fields.at(2), kAny);
    const auto last = number(fields.at(3), kLessonCount - 1);
    const auto read_aloud = number(fields.at(4), 1);
    if (!id || *id == 0 || !picture || !ticked || !last || !read_aloud || !is_name(fields.at(5))) {
        return std::nullopt;
    }
    return Learner{.id = *id,
                   .picture = static_cast<std::uint8_t>(*picture),
                   .name = std::string(fields.at(5)),
                   .ticked = *ticked,
                   .last = static_cast<LessonId>(*last),
                   .read_aloud = *read_aloud == 1};
}

}  // namespace

std::string tidy_name(std::string_view name) {
    std::string kept;
    std::size_t characters = 0;
    while (!name.empty() && characters < kNameLimit) {
        const Character next = first_character(name);
        // A byte that starts no character is stepped over, one at a time.
        const std::size_t length = std::max<std::size_t>(next.length, 1);
        const bool leading_space = kept.empty() && next.code_point == U' ';
        if (next.length != 0 && !is_control(next.code_point) && !leading_space) {
            kept.append(name.substr(0, length));
            ++characters;
        }
        name.remove_prefix(length);
    }
    while (kept.ends_with(' ')) {
        kept.pop_back();
    }
    return kept;
}

std::string write_learners(std::span<const Learner> learners) {
    std::string text = fmt::format("{}\n", kHeader);
    std::vector<std::uint32_t> written;
    for (const Learner& learner : learners) {
        if (written.size() == kLearnerLimit || learner.id == 0 ||
            std::ranges::find(written, learner.id) != written.end()) {
            continue;
        }
        written.push_back(learner.id);
        const unsigned picture = learner.picture < kPictureCount ? learner.picture : 0U;
        const auto last = static_cast<unsigned>(learner.last);
        text += fmt::format("{}\t{}\t{}\t{}\t{}\t{}\n", learner.id, picture, learner.ticked,
                            last < kLessonCount ? last : 0U, learner.read_aloud ? 1 : 0,
                            tidy_name(learner.name));
    }
    return text;
}

Result<std::vector<Learner>> read_learners(std::string_view text) {
    const std::optional<std::string_view> header = take_line(text);
    if (!header || *header != kHeader) {
        return std::unexpected(CubeError::invalid_learner_records);
    }

    std::vector<Learner> learners;
    while (!text.empty()) {
        const std::optional<std::string_view> line = take_line(text);
        std::optional<Learner> learner = line ? read_line(*line) : std::nullopt;
        if (!learner || learners.size() == kLearnerLimit ||
            std::ranges::find(learners, learner->id, &Learner::id) != learners.end()) {
            return std::unexpected(CubeError::invalid_learner_records);
        }
        learners.push_back(std::move(*learner));
    }
    return learners;
}

}  // namespace cube::teach
