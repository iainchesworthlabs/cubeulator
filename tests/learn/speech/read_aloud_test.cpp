// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
// Read aloud (ReadAloud).
#include "learn/speech/read_aloud.hpp"

#include <catch2/catch_test_macros.hpp>

#include <QLocale>

TEST_CASE("with no voice yet, read aloud says it has none", "[learn][speech]") {
    cube::app::ReadAloud speech;
    CHECK_FALSE(speech.available());
    speech.setLanguage(QLocale(QLocale::German));
    CHECK(speech.language().language() == QLocale::German);
}
