// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once

#include <QList>
#include <QLocale>
#include <QObject>
#include <QString>

#include <memory>

namespace cube::app {

// Something that can say words out loud: what ReadAloud speaks with. The build
// compiles one of these to be the device's own (make_device_voice):
//
//   voice_qt.cpp                  Qt TextToSpeech, which speaks with the
//                                 system's voices
//   platform/web/speech_web.cpp   the browser's speech
//   voice_none.cpp                nothing: a Qt kit without the speech module
//
// The tests have one of their own that makes no sound (tests/learn/speech).
class Voice : public QObject {
    Q_OBJECT

public:
    using QObject::QObject;

    // Makes ready to speak `language`. False if there is no voice for it, and
    // then nothing is to be said.
    [[nodiscard]] virtual bool setLanguage(const QLocale& language) = 0;
    // Says `text`, instead of whatever was being said.
    virtual void say(const QString& text) = 0;
    virtual void stop() = 0;
    // Whether something is being said now.
    [[nodiscard]] virtual bool speaking() const = 0;

signals:
    // What the device can speak has changed (some find their voices only after
    // they have started): setLanguage() is worth asking again.
    void voicesChanged();
    // speaking() may have changed.
    void speakingChanged();
};

// The device's own voice, or nullptr where there is none to be had.
[[nodiscard]] std::unique_ptr<Voice> make_device_voice();

// Which of `voices` - the languages the device's voices speak - should read
// words written in `wanted`: its index, or -1 if none can. Only a voice for the
// same language will do; of those, one from the same country comes first, then
// one that is used to the same script. A Hong Kong or Macao voice speaks
// Cantonese, so it is not one for Chinese from anywhere else.
[[nodiscard]] qsizetype best_voice(const QList<QLocale>& voices, const QLocale& wanted);

}  // namespace cube::app
