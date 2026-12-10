// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once

#include <functional>
#include <memory>

// What the device says a person needs in order to use the app, where Qt does not
// say it itself, and the screen reader's own gestures. Qt 6.12 reads the colour
// scheme and the request for less motion (QStyleHints, QAccessibilityHints);
// on iOS it reads nothing of the text size or of Differentiate Without Colour,
// and handles neither of VoiceOver's two-finger gestures.
namespace cube::platform::accessibility {

struct Preferences {
    // The device's text size as a multiple of its default: 1 where it has not
    // been changed, or where the platform does not say. Not clamped: how far
    // the screens can follow it is theirs to say (Theme.qml).
    double text_scale = 1.0;
    // Do not tell things apart by colour alone.
    bool differentiate_without_colour = false;
    // Draw text and edges with more contrast.
    bool increase_contrast = false;
};

[[nodiscard]] Preferences current();

// Calls `changed`, on the main thread, each time any of the preferences changes,
// for as long as what is returned is alive. Null where the platform has nothing
// to watch.
[[nodiscard]] std::shared_ptr<void> watch(const std::function<void()>& changed);

// What the screen reader's gestures do. Each returns whether it did anything,
// so that the system can say it did not.
struct Gestures {
    // VoiceOver's two-finger scrub: leave this screen, or close what is over it.
    std::function<bool()> back;
    // VoiceOver's two-finger double tap: the main thing the screen does.
    std::function<bool()> primary;
};

// Connects the gestures, once, for the life of the process, and keeps the
// system's colour inversion off the app's pixels: the cube on screen and the
// camera picture have to keep the colours of the cube in the hand.
void install(const Gestures& gestures);

}  // namespace cube::platform::accessibility
