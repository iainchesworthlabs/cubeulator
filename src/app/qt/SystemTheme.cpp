// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
#include "SystemTheme.hpp"

#include <QAccessibilityHints>
#include <QGuiApplication>
#include <QStyleHints>

SystemTheme::SystemTheme(QObject* parent) : QObject(parent) {
    connect(qApp->styleHints(), &QStyleHints::colorSchemeChanged, this,
            [this](Qt::ColorScheme) { emit darkChanged(); });
    connect(qApp->styleHints()->accessibility(), &QAccessibilityHints::motionPreferenceChanged,
            this, [this](Qt::MotionPreference) { emit reducedMotionChanged(); });
    connect(qApp->styleHints()->accessibility(), &QAccessibilityHints::contrastPreferenceChanged,
            this, [this](Qt::ContrastPreference) { emit accessibilityChanged(); });
    preferences_ = cube::platform::accessibility::current();
    watch_ = cube::platform::accessibility::watch([this]() { readPreferences(); });
}

void SystemTheme::readPreferences() {
    preferences_ = cube::platform::accessibility::current();
    emit accessibilityChanged();
}

qreal SystemTheme::textScale() const {
    return preferences_.text_scale;
}

bool SystemTheme::isHighContrast() const {
    return preferences_.increase_contrast ||
           qApp->styleHints()->accessibility()->contrastPreference() ==
               Qt::ContrastPreference::HighContrast;
}

bool SystemTheme::differentiateWithoutColour() const {
    return preferences_.differentiate_without_colour;
}

bool SystemTheme::isDark() const {
    return qApp->styleHints()->colorScheme() == Qt::ColorScheme::Dark;
}

bool SystemTheme::isReducedMotion() const {
    return qApp->styleHints()->accessibility()->motionPreference() ==
           Qt::MotionPreference::ReducedMotion;
}
