// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
#include "learn/drill/lesson_drill.hpp"

namespace cube::app {

LessonDrill::LessonDrill(const LessonParts& parts, QObject* parent)
    : QObject(parent), parts_(parts) {}

}  // namespace cube::app
