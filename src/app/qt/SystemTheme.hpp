// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once

#include "interfaces/accessibility.hpp"

#include <qqmlintegration.h>
#include <QObject>

#include <memory>

// Whether the OS is currently in dark mode, for Settings' "System (default)"
// appearance option. Deliberately not just a QML binding on
// Qt.styleHints.colorScheme: Qt's own docs note that property's change
// notifier isn't implemented for QML, so a binding on it won't update live
// when the user flips their OS theme while the app is running. This wraps
// the real QStyleHints::colorSchemeChanged C++ signal instead, so it does.
//
// The same goes for the operating system's request for less motion (Windows'
// "Show animations in Windows", macOS and iOS "Reduce motion", Android's
// "Remove animations", the browser's prefers-reduced-motion): Qt 6.12 reports
// it as QAccessibilityHints::motionPreference, and what each platform plugin
// reads is its own. A platform whose plugin reads nothing reports no
// preference, which is why Settings has a Motion row of its own as well.
//
// And what else the device asks for so that the app can be read: how large the
// text is, more contrast, and not telling things apart by colour alone. The
// platform says (interfaces/accessibility.hpp); contrast is also Qt's own
// QAccessibilityHints::contrastPreference, where its plugin reads one.
class SystemTheme : public QObject {
    Q_OBJECT
    QML_ELEMENT
    QML_SINGLETON

    Q_PROPERTY(bool dark READ isDark NOTIFY darkChanged)
    Q_PROPERTY(bool reducedMotion READ isReducedMotion NOTIFY reducedMotionChanged)
    // 1 is the device's default text size. Not clamped; Theme.qml does that.
    Q_PROPERTY(qreal textScale READ textScale NOTIFY accessibilityChanged)
    Q_PROPERTY(bool highContrast READ isHighContrast NOTIFY accessibilityChanged)
    Q_PROPERTY(
        bool differentiateWithoutColour READ differentiateWithoutColour NOTIFY accessibilityChanged)

public:
    explicit SystemTheme(QObject* parent = nullptr);

    [[nodiscard]] bool isDark() const;
    [[nodiscard]] bool isReducedMotion() const;
    [[nodiscard]] qreal textScale() const;
    [[nodiscard]] bool isHighContrast() const;
    [[nodiscard]] bool differentiateWithoutColour() const;

signals:
    void darkChanged();
    void reducedMotionChanged();
    void accessibilityChanged();

private:
    void readPreferences();

    cube::platform::accessibility::Preferences preferences_;
    std::shared_ptr<void> watch_;
};
