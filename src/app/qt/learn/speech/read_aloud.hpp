// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once

#include <QLocale>
#include <QObject>
#include <QString>

namespace cube::app {

class LearnerStore;

// Reads words out with the device's own voice, in the app's language
// (docs/design/teaching/README.md, "Read aloud"). Nothing is sent anywhere.
// QML knows it as `ReadAloud`.
//
// A stub until package P5 writes it: no voice, so `available` is false and the
// speaker buttons stay hidden.
class ReadAloud : public QObject {
    Q_OBJECT

    // Whether the device has a voice for the app's language.
    Q_PROPERTY(bool available READ available NOTIFY availableChanged)

public:
    // Whether to read aloud is kept in the current learner's record.
    explicit ReadAloud(LearnerStore& learners, QObject* parent = nullptr);

    [[nodiscard]] bool available() const noexcept { return false; }

    // The language to speak in: the app's, which AppRuntime hands over at start
    // and on every change.
    void setLanguage(const QLocale& language);
    [[nodiscard]] const QLocale& language() const noexcept { return language_; }

    // Reads `text`, instead of whatever was being read.
    Q_INVOKABLE void say(const QString& text);
    Q_INVOKABLE void stop();

signals:
    void availableChanged();

private:
    LearnerStore& learners_;
    QLocale language_;
};

}  // namespace cube::app
