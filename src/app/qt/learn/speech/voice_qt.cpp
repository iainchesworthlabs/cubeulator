// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
// The device's voice through Qt TextToSpeech, which speaks with whatever the
// system has: the Windows and Apple voices, speech-dispatcher on Linux,
// Android's engine. All of them speak on the device.
#include "learn/speech/voice.hpp"

#include <QStringList>
#include <QTextToSpeech>

namespace cube::app {

namespace {

// Qt's engine for its own tests, which says nothing: not a voice.
const QLatin1String kSaysNothing("mock");

class QtVoice final : public Voice {
public:
    // The engine is a child, so that a test can find it and turn it down.
    QtVoice() : speech_(new QTextToSpeech(this)) {
        connect(speech_, &QTextToSpeech::stateChanged, this, [this]() { stateChanged(); });
    }

    bool setLanguage(const QLocale& language) override {
        if (speech_->engine() == kSaysNothing) {
            return false;
        }
        const QList<QLocale> voices = speech_->availableLocales();
        listed_ = !voices.isEmpty();
        const qsizetype best = best_voice(voices, language);
        if (best < 0) {
            return false;
        }
        speech_->setLocale(voices.at(best));
        return true;
    }

    void say(const QString& text) override { speech_->say(text); }

    void stop() override { speech_->stop(); }

    bool speaking() const override {
        const QTextToSpeech::State state = speech_->state();
        return state == QTextToSpeech::Speaking || state == QTextToSpeech::Synthesizing ||
               state == QTextToSpeech::Paused;
    }

private:
    void stateChanged() {
        // Some engines (speech-dispatcher, Android) are not ready at once, and
        // can name their voices only when they are.
        if (!listed_ && speech_->state() == QTextToSpeech::Ready &&
            !speech_->availableLocales().isEmpty()) {
            listed_ = true;
            emit voicesChanged();
        }
        emit speakingChanged();
    }

    QTextToSpeech* speech_;
    // Whether the engine has named any voices yet.
    bool listed_ = false;
};

}  // namespace

std::unique_ptr<Voice> make_device_voice() {
    // Without a real engine, QTextToSpeech would warn and be of no use.
    QStringList engines = QTextToSpeech::availableEngines();
    engines.removeAll(kSaysNothing);
    if (engines.isEmpty()) {
        return nullptr;
    }
    return std::make_unique<QtVoice>();
}

}  // namespace cube::app
