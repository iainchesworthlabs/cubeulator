// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once

#include "learn/speech/voice.hpp"

#include <QLocale>
#include <QObject>
#include <QString>

#include <cstdint>
#include <memory>

namespace cube::app {

class LearnerStore;

// Reads words out with the device's own voice, in the app's language
// (docs/design/teaching/README.md, "Read aloud"). Nothing is sent anywhere.
// QML knows it as `ReadAloud`, and the speaker button is SpeakButton.qml.
//
// The voice is made the first time something asks for it - a speaker button
// coming up - and not at start-up, which should not wait for a speech engine.
class ReadAloud : public QObject {
    Q_OBJECT

    // Whether the device has a voice for the app's language.
    Q_PROPERTY(bool available READ available NOTIFY availableChanged)
    // The words being read out now, or "".
    Q_PROPERTY(QString reading READ reading NOTIFY readingChanged)
    // Whether the one learning wants words read to them: off until they press a
    // speaker button, and then kept on their card.
    Q_PROPERTY(bool wanted READ wanted WRITE setWanted NOTIFY wantedChanged)

public:
    using VoiceMaker = std::unique_ptr<Voice> (*)();

    explicit ReadAloud(LearnerStore& learners, QObject* parent = nullptr);

    // For a test program: every ReadAloud that has not yet made its voice makes
    // it with `maker`, not make_device_voice, so that a run makes no sound.
    static void replaceDeviceVoice(VoiceMaker maker) noexcept;

    [[nodiscard]] bool available();
    [[nodiscard]] const QString& reading() const noexcept { return reading_; }
    [[nodiscard]] bool wanted() const;
    void setWanted(bool wanted);

    // The language to speak in: the app's, which AppRuntime hands over at start
    // and on every change.
    void setLanguage(const QLocale& language);
    [[nodiscard]] const QLocale& language() const noexcept { return language_; }

    // Reads `text`, instead of whatever was being read. Does nothing where
    // there is no voice.
    Q_INVOKABLE void say(const QString& text);
    Q_INVOKABLE void stop();

    // What it speaks with, or nullptr where there is nothing to. For the tests.
    [[nodiscard]] Voice* voice();

signals:
    void availableChanged();
    void readingChanged();
    void wantedChanged();

private:
    void chooseVoice();
    void setReading(const QString& text);
    void learnerChanged();

    LearnerStore& learners_;
    QLocale language_;
    std::unique_ptr<Voice> voice_;
    bool voice_made_ = false;
    bool available_ = false;
    QString reading_;
    // The one learning, and what they want, as last seen.
    std::uint32_t learner_ = 0;
    bool wanted_ = false;
};

}  // namespace cube::app
