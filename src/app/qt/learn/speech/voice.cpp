// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
#include "learn/speech/voice.hpp"

namespace cube::app {

namespace {

[[nodiscard]] bool speaks_cantonese(const QLocale& locale) {
    return locale.language() == QLocale::Chinese &&
           (locale.territory() == QLocale::HongKong || locale.territory() == QLocale::Macao);
}

}  // namespace

qsizetype best_voice(const QList<QLocale>& voices, const QLocale& wanted) {
    qsizetype best = -1;
    int best_score = -1;
    for (qsizetype i = 0; i < voices.size(); ++i) {
        const QLocale& voice = voices.at(i);
        if (voice.language() != wanted.language() ||
            (speaks_cantonese(voice) && !speaks_cantonese(wanted))) {
            continue;
        }
        const int score = (voice.territory() == wanted.territory() ? 2 : 0) +
                          (voice.script() == wanted.script() ? 1 : 0);
        if (score > best_score) {
            best = i;
            best_score = score;
        }
    }
    return best;
}

}  // namespace cube::app
