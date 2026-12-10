// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
#include "silent_voice.hpp"

#include <catch2/catch_test_macros.hpp>

namespace cube::test {

std::unique_ptr<cube::app::Voice> make_silent_voice() {
    return std::make_unique<SilentVoice>();
}

SilentVoice& silent_voice_of(cube::app::ReadAloud& speech) {
    auto* voice = dynamic_cast<SilentVoice*>(speech.voice());
    REQUIRE(voice != nullptr);
    return *voice;
}

}  // namespace cube::test

namespace {

// Before main(), and so before the program makes any controller.
[[maybe_unused]] const bool kNoSound = [] {
    cube::app::ReadAloud::replaceDeviceVoice(&cube::test::make_silent_voice);
    return true;
}();

}  // namespace
