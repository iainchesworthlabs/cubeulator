// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
// Reading aloud in the browser: Qt for WebAssembly has no speech module, so
// this speaks with the page's own speechSynthesis, behind the same interface
// (learn/speech/voice.hpp). The page's half is speech_web.js.
//
// The Qt thread here is the browser's main thread, which is where the page
// calls back.
#include "learn/speech/voice.hpp"

#include <emscripten.h>

#include <QByteArray>
#include <QMetaObject>
#include <QString>
#include <QStringList>

#include <string>

// Provided by speech_web.js.
extern "C" {
// Whether this browser can speak. If it can, it calls cube_web_speech_changed()
// from then on whenever its list of voices changes.
int cube_web_speech_watch();
// Writes the voices that speak on this device to cube_web_speech_buffer(), one
// a line as "<language tag>\t<id>", and returns how many bytes that took.
int cube_web_speech_voices();
// Says `text` with the voice of this id, instead of anything else, and calls
// cube_web_speech_done(utterance) when it has finished or cannot be said.
void cube_web_speech_say(int utterance, const char* voice, int voice_length, const char* text,
                         int text_length);
void cube_web_speech_stop();
}

namespace cube::app {

namespace {

class WebVoice;

// The one the page's calls are for: the app has one ReadAloud.
WebVoice* g_voice = nullptr;
// Where the page writes the list of voices.
std::string g_buffer;

class WebVoice final : public Voice {
public:
    WebVoice() { g_voice = this; }
    WebVoice(const WebVoice&) = delete;
    WebVoice& operator=(const WebVoice&) = delete;
    WebVoice(WebVoice&&) = delete;
    WebVoice& operator=(WebVoice&&) = delete;
    ~WebVoice() override {
        if (g_voice == this) {
            g_voice = nullptr;
        }
    }

    bool setLanguage(const QLocale& language) override {
        const int length = cube_web_speech_voices();
        const QStringList lines =
            QString::fromUtf8(g_buffer.data(), length).split(u'\n', Qt::SkipEmptyParts);
        QList<QLocale> languages;
        QStringList ids;
        for (const QString& line : lines) {
            const qsizetype tab = line.indexOf(u'\t');
            if (tab > 0) {
                languages.append(QLocale(line.left(tab)));
                ids.append(line.mid(tab + 1));
            }
        }
        const qsizetype best = best_voice(languages, language);
        id_ = best < 0 ? QByteArray() : ids.at(best).toUtf8();
        return best >= 0;
    }

    void say(const QString& text) override {
        const QByteArray words = text.toUtf8();
        speaking_ = true;
        cube_web_speech_say(++utterance_, id_.constData(), static_cast<int>(id_.size()),
                            words.constData(), static_cast<int>(words.size()));
        emit speakingChanged();
    }

    void stop() override {
        cube_web_speech_stop();
        // The page will say that what was stopped has ended, which is not news.
        ++utterance_;
        finished();
    }

    bool speaking() const override { return speaking_; }

    void done(int utterance) {
        if (utterance == utterance_) {
            finished();
        }
    }

private:
    void finished() {
        if (speaking_) {
            speaking_ = false;
            emit speakingChanged();
        }
    }

    // The chosen voice.
    QByteArray id_;
    int utterance_ = 0;
    bool speaking_ = false;
};

}  // namespace

std::unique_ptr<Voice> make_device_voice() {
    if (cube_web_speech_watch() == 0) {
        return nullptr;
    }
    return std::make_unique<WebVoice>();
}

}  // namespace cube::app

extern "C" {

// Room for the list of voices the page is about to write.
EMSCRIPTEN_KEEPALIVE char* cube_web_speech_buffer(int bytes) {
    cube::app::g_buffer.assign(static_cast<std::size_t>(bytes), '\0');
    return cube::app::g_buffer.data();
}

// Both of these reach the voice through Qt's event loop, not from inside the
// browser's own callback.
EMSCRIPTEN_KEEPALIVE void cube_web_speech_changed() {
    if (cube::app::WebVoice* voice = cube::app::g_voice; voice != nullptr) {
        QMetaObject::invokeMethod(
            voice, [voice]() { emit voice->voicesChanged(); }, Qt::QueuedConnection);
    }
}

EMSCRIPTEN_KEEPALIVE void cube_web_speech_done(int utterance) {
    if (cube::app::WebVoice* voice = cube::app::g_voice; voice != nullptr) {
        QMetaObject::invokeMethod(
            voice, [voice, utterance]() { voice->done(utterance); }, Qt::QueuedConnection);
    }
}

}  // extern "C"
