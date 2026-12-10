// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
#include "learn/help/lesson_help.hpp"

namespace cube::app {

LessonHelp::LessonHelp(const LessonParts& parts, QObject* parent)
    : QObject(parent), parts_(parts) {}

}  // namespace cube::app
