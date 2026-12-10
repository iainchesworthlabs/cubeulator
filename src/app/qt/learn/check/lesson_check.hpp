// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once

#include "learn/common/lesson_parts.hpp"

#include <QObject>

namespace cube::app {

// Behind CheckPanel.qml: reads the learner's cube through the lessons' camera
// and says how they got on (cube::teach::check). QML knows it as `LessonCheck`.
//
// A stub until package P8 writes it.
class LessonCheck : public QObject {
    Q_OBJECT

public:
    explicit LessonCheck(const LessonParts& parts, QObject* parent = nullptr);

    [[nodiscard]] const LessonParts& parts() const noexcept { return parts_; }

private:
    LessonParts parts_;
};

}  // namespace cube::app
