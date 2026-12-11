// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
// The device's own voice, through Qt TextToSpeech, with its volume at nothing:
// that the app's voice finds one, speaks and stops. Skipped where there is no
// English voice or nowhere to play to, which is most build servers.
#include "learn/speech/voice.hpp"

#include <catch2/catch_test_macros.hpp>

#include <QAudioDevice>
#include <QCoreApplication>
#include <QElapsedTimer>
#include <QEventLoop>
#include <QLocale>
#include <QMediaDevices>
#include <QTextToSpeech>

#include <functional>

namespace {

[[nodiscard]] bool wait_until(const std::function<bool()>& done) {
    QElapsedTimer waited;
    waited.start();
    while (!done() && waited.elapsed() < 20'000) {
        QCoreApplication::processEvents(QEventLoop::AllEvents, 20);
    }
    return done();
}

}  // namespace

TEST_CASE("the device's own voice speaks, turned all the way down", "[learn][speech][device]") {
    const std::unique_ptr<cube::app::Voice> voice = cube::app::make_device_voice();
    if (voice == nullptr || !voice->setLanguage(QLocale(QLocale::English))) {
        SKIP("this machine has no English voice");
    }
    if (QMediaDevices::defaultAudioOutput().isNull()) {
        SKIP("this machine has nowhere to play to");
    }
    auto* engine = voice->findChild<QTextToSpeech*>();
    REQUIRE(engine != nullptr);
    // Nothing may be heard.
    engine->setVolume(0.0);
    REQUIRE(engine->volume() == 0.0);

    voice->say(QStringLiteral("Hold your cube with yellow on top."));
    const bool started =
        wait_until([&]() { return voice->speaking() || engine->state() == QTextToSpeech::Error; });
    if (engine->state() == QTextToSpeech::Error) {
        SKIP("the engine cannot play here: " << engine->errorString().toStdString());
    }
    // A build server can take the words, never say them and report nothing
    // wrong (macOS's does). On somebody's own machine that is a fault.
    if (!started && qEnvironmentVariableIsSet("CI")) {
        SKIP("this build server never started to speak");
    }
    REQUIRE(started);
    INFO("engine " << engine->engine().toStdString() << ", voice "
                   << engine->voice().name().toStdString());

    // It comes to the end by itself...
    CHECK(wait_until([&]() { return !voice->speaking(); }));

    // ...or is stopped on the way.
    voice->say(QStringLiteral("Find an edge with white on it. Turn the side it is on."));
    REQUIRE(wait_until([&]() { return voice->speaking(); }));
    voice->stop();
    CHECK(wait_until([&]() { return !voice->speaking(); }));
}
