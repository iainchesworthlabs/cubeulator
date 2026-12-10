// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
#include "learn/cards/learner_store.hpp"

namespace cube::app {

namespace {

[[nodiscard]] QVariantMap to_map(const cube::teach::Learner& learner) {
    return QVariantMap{
        {QStringLiteral("id"), static_cast<int>(learner.id)},
        {QStringLiteral("picture"), static_cast<int>(learner.picture)},
        {QStringLiteral("name"), QString::fromStdString(learner.name)},
        {QStringLiteral("ticked"), static_cast<int>(learner.ticked)},
        {QStringLiteral("last"), static_cast<int>(learner.last)},
        {QStringLiteral("readAloud"), learner.read_aloud},
    };
}

}  // namespace

LearnerStore::LearnerStore(QObject* parent)
    : QObject(parent), learners_{cube::teach::Learner{.id = 1}} {}

QString LearnerStore::deviceKind() const {
    return QStringLiteral("family");
}

QString LearnerStore::opensOn() const {
    return QStringLiteral("path");
}

QVariantList LearnerStore::learners() const {
    QVariantList list;
    list.reserve(static_cast<qsizetype>(learners_.size()));
    for (const cube::teach::Learner& learner : learners_) {
        list.append(to_map(learner));
    }
    return list;
}

QVariantMap LearnerStore::current() const {
    return to_map(currentLearner());
}

const cube::teach::Learner& LearnerStore::currentLearner() const {
    return learners_.front();
}

void LearnerStore::update(const cube::teach::Learner& learner) {
    for (cube::teach::Learner& kept : learners_) {
        if (kept.id == learner.id && kept != learner) {
            kept = learner;
            emit learnersChanged();
            emit currentChanged();
            return;
        }
    }
}

int LearnerStore::add(int /*picture*/, const QString& /*name*/) {
    return 0;
}

bool LearnerStore::select(int /*id*/) {
    return false;
}

bool LearnerStore::remove(int /*id*/) {
    return false;
}

}  // namespace cube::app
