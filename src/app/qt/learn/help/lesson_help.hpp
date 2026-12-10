// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once

#include "learn/common/lesson_parts.hpp"

#include <QObject>

namespace cube::app {

// Behind HelpPanel.qml: help one layer at a time - which piece, the idea, then
// the exact turns with the camera following them (cube::teach::next_step, and
// the lessons' own solve and hold). QML knows it as `LessonHelp`.
//
// A stub until package P9 writes it.
class LessonHelp : public QObject {
    Q_OBJECT

public:
    explicit LessonHelp(const LessonParts& parts, QObject* parent = nullptr);

    [[nodiscard]] const LessonParts& parts() const noexcept { return parts_; }

private:
    LessonParts parts_;
};

}  // namespace cube::app
