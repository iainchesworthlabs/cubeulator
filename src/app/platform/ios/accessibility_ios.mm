// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
// iOS: Dynamic Type, Differentiate Without Colour and Increase Contrast, and
// VoiceOver's two-finger gestures. Qt 6.12's iOS plugin reads none of the first
// two and answers none of the gestures (qiostheme.mm, quiaccessibilityelement.mm).
#include "interfaces/accessibility.hpp"

#import <UIKit/UIKit.h>
#import <objc/runtime.h>

#include <functional>
#include <memory>
#include <string>

namespace cube::platform::accessibility {
namespace {

// The size of the body text style at the default setting, "Large".
constexpr double kDefaultBodyPoints = 17.0;

// Held for the life of the process: the methods added to Qt's view call these.
Gestures& installed_gestures() {
    static Gestures gestures;
    return gestures;
}

// Adds a method that returns a BOOL to a class that does not define it itself
// (what it inherits is then overridden for it, and for nothing else).
void add_bool_method(Class view, SEL selector, BOOL (^body)(id)) {
    // The signature in the runtime's own notation: the return type, then self
    // and the selector.
    const std::string types = std::string(@encode(BOOL)) + "@:";
    class_addMethod(view, selector, imp_implementationWithBlock(body), types.c_str());
}

}  // namespace

Preferences current() {
    UIFont* body = [UIFont preferredFontForTextStyle:UIFontTextStyleBody];
    return Preferences{
        .text_scale = body.pointSize / kDefaultBodyPoints,
        .differentiate_without_colour = UIAccessibilityShouldDifferentiateWithoutColor() == YES,
        .increase_contrast = UIAccessibilityDarkerSystemColorsEnabled() == YES,
    };
}

std::shared_ptr<void> watch(const std::function<void()>& changed) {
    const auto callback = std::make_shared<std::function<void()>>(changed);
    NSNotificationCenter* centre = [NSNotificationCenter defaultCenter];
    NSMutableArray* observers = [NSMutableArray array];
    for (NSNotificationName name in @[
             UIContentSizeCategoryDidChangeNotification,
             UIAccessibilityShouldDifferentiateWithoutColorDidChangeNotification,
             UIAccessibilityDarkerSystemColorsStatusDidChangeNotification
         ]) {
        [observers addObject:[centre addObserverForName:name
                                                 object:nil
                                                  queue:[NSOperationQueue mainQueue]
                                             usingBlock:^(NSNotification*) {
                                               (*callback)();
                                             }]];
    }
    // The handle's own pointer is only something to own: what matters is that
    // the observers go when it does.
    return std::shared_ptr<void>(callback.get(), [callback, observers](void*) {
        for (id observer in observers) {
            [[NSNotificationCenter defaultCenter] removeObserver:observer];
        }
    });
}

void install(const Gestures& gestures) {
    installed_gestures() = gestures;

    // Qt's view, the accessibility container every element of the app is in, so
    // a gesture made on any of them arrives here. The class is Qt's own; if a
    // later Qt renames it, nothing is added and nothing else changes.
    const Class view = NSClassFromString(@"QUIView");
    if (view == nil) {
        return;
    }
    add_bool_method(view, @selector(accessibilityPerformEscape), ^BOOL(id) {
      const auto& back = installed_gestures().back;
      return back && back() ? YES : NO;
    });
    add_bool_method(view, @selector(accessibilityPerformMagicTap), ^BOOL(id) {
      const auto& primary = installed_gestures().primary;
      return primary && primary() ? YES : NO;
    });
    // Smart Invert would show a cube with the wrong colours on it.
    add_bool_method(view, @selector(accessibilityIgnoresInvertColors), ^BOOL(id) {
      return YES;
    });
}

}  // namespace cube::platform::accessibility
