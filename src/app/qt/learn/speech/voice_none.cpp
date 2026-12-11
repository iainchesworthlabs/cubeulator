// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
// No voice: the build's Qt has no speech module, so the speaker buttons stay
// hidden (files.cmake).
#include "learn/speech/voice.hpp"

namespace cube::app {

std::unique_ptr<Voice> make_device_voice() {
    return nullptr;
}

}  // namespace cube::app
