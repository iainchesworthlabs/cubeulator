// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once

#include "learn/common/lesson_parts.hpp"

#include <QObject>

namespace cube::app {

// Behind DrillPanel.qml and ComeBackPanel.qml: sets up one situation at a time
// to practise on (cube::teach::make_drill), and gets a learner whose cube is
// not far enough along to the start of a lesson. QML knows it as `LessonDrill`.
//
// A stub until package P10 writes it.
class LessonDrill : public QObject {
    Q_OBJECT

public:
    explicit LessonDrill(const LessonParts& parts, QObject* parent = nullptr);

    [[nodiscard]] const LessonParts& parts() const noexcept { return parts_; }

private:
    LessonParts parts_;
};

}  // namespace cube::app
