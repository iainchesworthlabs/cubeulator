// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
// The platforms that have nothing of their own to say here: what Qt reads is all
// there is, and their screen readers have no gestures for the app to answer.
#include "interfaces/accessibility.hpp"

#include <functional>
#include <memory>

namespace cube::platform::accessibility {

Preferences current() {
    return {};
}

std::shared_ptr<void> watch(const std::function<void()>& /*changed*/) {
    return nullptr;
}

void install(const Gestures& /*gestures*/) {}

}  // namespace cube::platform::accessibility
