// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
#include "learn/speech/read_aloud.hpp"

#include "learn/cards/learner_store.hpp"

namespace cube::app {

namespace {

// What makes the voice: the device's own, except in a test program.
ReadAloud::VoiceMaker g_voice_maker = &make_device_voice;

}  // namespace

ReadAloud::ReadAloud(LearnerStore& learners, QObject* parent)
    : QObject(parent),
      learners_(learners),
      learner_(learners.currentLearner().id),
      wanted_(learners.currentLearner().read_aloud) {
    connect(&learners, &LearnerStore::currentChanged, this, &ReadAloud::learnerChanged);
}

void ReadAloud::replaceDeviceVoice(VoiceMaker maker) noexcept {
    g_voice_maker = maker;
}

Voice* ReadAloud::voice() {
    if (!voice_made_) {
        voice_made_ = true;
        voice_ = g_voice_maker();
        if (voice_) {
            available_ = voice_->setLanguage(language_);
            connect(voice_.get(), &Voice::voicesChanged, this, &ReadAloud::chooseVoice);
            connect(voice_.get(), &Voice::speakingChanged, this, [this]() {
                if (!voice_->speaking()) {
                    setReading({});
                }
            });
        }
    }
    return voice_.get();
}

bool ReadAloud::available() {
    (void)voice();
    return available_;
}

bool ReadAloud::wanted() const {
    return learners_.currentLearner().read_aloud;
}

void ReadAloud::setWanted(bool wanted) {
    cube::teach::Learner learner = learners_.currentLearner();
    if (learner.read_aloud == wanted) {
        return;
    }
    learner.read_aloud = wanted;
    // Which comes back as currentChanged, and so as wantedChanged.
    learners_.update(learner);
}

void ReadAloud::setLanguage(const QLocale& language) {
    language_ = language;
    if (voice_) {
        // Whatever was being read was in the other language.
        stop();
        chooseVoice();
    }
}

void ReadAloud::say(const QString& text) {
    if (!available() || text.trimmed().isEmpty()) {
        return;
    }
    voice_->say(text);
    setReading(text);
}

void ReadAloud::stop() {
    if (voice_) {
        voice_->stop();
    }
    setReading({});
}

void ReadAloud::chooseVoice() {
    const bool found = voice_->setLanguage(language_);
    if (found != available_) {
        available_ = found;
        emit availableChanged();
    }
}

void ReadAloud::setReading(const QString& text) {
    if (reading_ != text) {
        reading_ = text;
        emit readingChanged();
    }
}

void ReadAloud::learnerChanged() {
    const cube::teach::Learner& learner = learners_.currentLearner();
    if (learner.id != learner_) {
        // Someone else's turn: not their words.
        learner_ = learner.id;
        stop();
    }
    if (learner.read_aloud != wanted_) {
        wanted_ = learner.read_aloud;
        emit wantedChanged();
    }
}

}  // namespace cube::app
