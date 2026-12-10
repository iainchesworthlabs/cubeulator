// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
#include "learn/check/lesson_check.hpp"

namespace cube::app {

LessonCheck::LessonCheck(const LessonParts& parts, QObject* parent)
    : QObject(parent), parts_(parts) {}

}  // namespace cube::app
