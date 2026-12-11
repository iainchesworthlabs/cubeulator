// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
// Read aloud (ReadAloud), with a voice that makes no sound.
#include "silent_voice.hpp"

#include "learn/cards/learner_store.hpp"
#include "learn/speech/read_aloud.hpp"

#include <catch2/catch_test_macros.hpp>

#include <QList>
#include <QLocale>
#include <QString>

using cube::app::best_voice;
using cube::app::LearnerStore;
using cube::app::ReadAloud;
using cube::test::silent_voice_of;

namespace {

const QString kWords = QStringLiteral("Hold your cube with yellow on top.");
const QString kMore = QStringLiteral("Find an edge with white on it.");

// Read aloud for a learner who has not asked for it yet.
struct Fixture {
    Fixture() {
        cube::teach::Learner learner = learners.currentLearner();
        learner.read_aloud = false;
        learners.update(learner);
        speech.setLanguage(QLocale(QLocale::English, QLocale::Australia));
    }

    LearnerStore learners;
    ReadAloud speech{learners};
};

// How many times `signal` is sent while this is alive.
class Count {
public:
    template <typename Signal>
    Count(const ReadAloud& speech, Signal signal)
        : connection_(QObject::connect(&speech, signal, [this]() { ++times; })) {}
    ~Count() { QObject::disconnect(connection_); }
    Count(const Count&) = delete;
    Count& operator=(const Count&) = delete;
    Count(Count&&) = delete;
    Count& operator=(Count&&) = delete;

    int times = 0;

private:
    QMetaObject::Connection connection_;
};

}  // namespace

TEST_CASE("there is a voice only for a language the device can speak", "[learn][speech]") {
    Fixture f;
    CHECK(f.speech.available());

    Count changed(f.speech, &ReadAloud::availableChanged);
    f.speech.setLanguage(QLocale(QLocale::Yiddish));
    CHECK(f.speech.language().language() == QLocale::Yiddish);
    CHECK_FALSE(f.speech.available());
    CHECK(changed.times == 1);

    // And then nothing is said.
    f.speech.say(kWords);
    CHECK(silent_voice_of(f.speech).said.isEmpty());
    CHECK(f.speech.reading().isEmpty());

    f.speech.setLanguage(QLocale(QLocale::German));
    CHECK(f.speech.available());
    CHECK(changed.times == 2);
}

TEST_CASE("a voice that turns up later is noticed", "[learn][speech]") {
    Fixture f;
    auto& voice = silent_voice_of(f.speech);
    voice.setPresent(false);
    CHECK_FALSE(f.speech.available());

    Count changed(f.speech, &ReadAloud::availableChanged);
    voice.setPresent(true);
    CHECK(f.speech.available());
    CHECK(changed.times == 1);
}

TEST_CASE("a device with nothing to speak with has no voice", "[learn][speech]") {
    ReadAloud::replaceDeviceVoice([]() -> std::unique_ptr<cube::app::Voice> { return nullptr; });
    Fixture f;
    CHECK_FALSE(f.speech.available());
    CHECK(f.speech.voice() == nullptr);
    f.speech.say(kWords);
    f.speech.stop();
    f.speech.setLanguage(QLocale(QLocale::German));
    CHECK_FALSE(f.speech.available());
    CHECK(f.speech.reading().isEmpty());
    ReadAloud::replaceDeviceVoice(&cube::test::make_silent_voice);
}

TEST_CASE("it says which words it is reading until they are over", "[learn][speech]") {
    Fixture f;
    auto& voice = silent_voice_of(f.speech);

    f.speech.say(kWords);
    CHECK(voice.said == QStringList{kWords});
    CHECK(f.speech.reading() == kWords);

    // Other words take their place.
    f.speech.say(kMore);
    CHECK(f.speech.reading() == kMore);

    voice.finish();
    CHECK(f.speech.reading().isEmpty());

    f.speech.say(kWords);
    f.speech.stop();
    CHECK_FALSE(voice.speaking());
    CHECK(f.speech.reading().isEmpty());

    // No words at all are not read.
    voice.said.clear();
    f.speech.say(QStringLiteral("  "));
    CHECK(voice.said.isEmpty());
}

TEST_CASE("a change of language stops the reading", "[learn][speech]") {
    Fixture f;
    f.speech.say(kWords);
    f.speech.setLanguage(QLocale(QLocale::French));
    CHECK_FALSE(silent_voice_of(f.speech).speaking());
    CHECK(f.speech.reading().isEmpty());
}

TEST_CASE("whether to read aloud is off at first and kept with the learner", "[learn][speech]") {
    Fixture f;
    CHECK_FALSE(f.speech.wanted());

    Count changed(f.speech, &ReadAloud::wantedChanged);
    f.speech.setWanted(true);
    CHECK(f.speech.wanted());
    CHECK(f.learners.currentLearner().read_aloud);
    CHECK(changed.times == 1);

    f.speech.setWanted(true);
    CHECK(changed.times == 1);

    // A change made to the record is heard of too.
    cube::teach::Learner learner = f.learners.currentLearner();
    learner.read_aloud = false;
    f.learners.update(learner);
    CHECK_FALSE(f.speech.wanted());
    CHECK(changed.times == 2);
}

TEST_CASE("the device's voice is chosen by language, then country", "[learn][speech]") {
    const QList<QLocale> voices{QLocale("de_DE"), QLocale("en_US"), QLocale("en_GB"),
                                QLocale("en_AU"), QLocale("he_IL")};
    CHECK(best_voice(voices, QLocale("en_AU")) == 3);
    CHECK(best_voice(voices, QLocale("en_GB")) == 2);
    // No voice from there: the first of the language.
    CHECK(best_voice(voices, QLocale("en_IN")) == 1);
    CHECK(best_voice(voices, QLocale("de")) == 0);
    CHECK(best_voice(voices, QLocale("he")) == 4);
    CHECK(best_voice(voices, QLocale("fr_FR")) == -1);
    CHECK(best_voice({}, QLocale("en")) == -1);
}

TEST_CASE("a Cantonese voice does not read Mandarin", "[learn][speech]") {
    const QLocale chinese("zh_CN");
    CHECK(best_voice({QLocale("zh_HK")}, chinese) == -1);
    // Taiwan's voice speaks Mandarin, and does; China's comes first.
    CHECK(best_voice({QLocale("zh_HK"), QLocale("zh_TW")}, chinese) == 1);
    CHECK(best_voice({QLocale("zh_TW"), QLocale("zh_CN")}, chinese) == 1);
    CHECK(best_voice({QLocale("zh_HK")}, QLocale("zh_HK")) == 0);
}
