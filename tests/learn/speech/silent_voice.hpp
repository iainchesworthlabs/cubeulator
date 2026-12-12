// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
// A voice that makes no sound. Any test program with silent_voice.cpp in it
// gives every ReadAloud one of these in place of the device's own voice, so a
// run never talks out of the speakers, and has a voice on a machine that has
// none.
#pragma once

#include "learn/speech/read_aloud.hpp"

#include <QStringList>

namespace cube::test {

// Speaks every language but Yiddish (which devices mostly cannot), keeps what
// it was asked to say, and is "speaking" until it is stopped or told that it
// has finished.
class SilentVoice final : public cube::app::Voice {
public:
    bool setLanguage(const QLocale& language) override {
        return present_ && language.language() != QLocale::Yiddish;
    }
    void say(const QString& text) override {
        said.append(text);
        setSpeaking(true);
    }
    void stop() override { setSpeaking(false); }
    bool speaking() const override { return speaking_; }

    // Comes to the end of the words.
    void finish() { setSpeaking(false); }
    // The device gains or loses its voices, as a browser does a moment after
    // it starts.
    void setPresent(bool present) {
        present_ = present;
        emit voicesChanged();
    }

    QStringList said;

private:
    void setSpeaking(bool speaking) {
        speaking_ = speaking;
        emit speakingChanged();
    }

    bool present_ = true;
    bool speaking_ = false;
};

[[nodiscard]] std::unique_ptr<cube::app::Voice> make_silent_voice();

// The silent voice `speech` speaks with.
[[nodiscard]] SilentVoice& silent_voice_of(cube::app::ReadAloud& speech);

}  // namespace cube::test
