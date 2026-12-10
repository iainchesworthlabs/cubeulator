// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
#include "learn/speech/read_aloud.hpp"

namespace cube::app {

ReadAloud::ReadAloud(LearnerStore& learners, QObject* parent)
    : QObject(parent), learners_(learners) {}

void ReadAloud::setLanguage(const QLocale& language) {
    language_ = language;
}

void ReadAloud::say(const QString& /*text*/) {}

void ReadAloud::stop() {}

}  // namespace cube::app
