// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
#include "learn/cards/learner_store.hpp"

#include "controllers/solve_history.hpp"

#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QSaveFile>
#include <QSettings>

#include <algorithm>
#include <cstddef>
#include <optional>
#include <string>
#include <string_view>
#include <utility>

namespace cube::app {

namespace {

using cube::platform::platform_info::DeviceKind;
using cube::teach::Learner;
using cube::teach::LessonId;

constexpr auto kRecordsKey = "learn/records";
constexpr auto kUnreadableKey = "learn/unreadableRecords";
constexpr auto kCurrentKey = "learn/current";
constexpr auto kNoPictureKey = "learn/noPicture";
constexpr auto kFileName = "learners.txt";
// A full house of the longest records is a few kilobytes. A file far past that
// is not records, and is not read into memory to find out.
constexpr qint64 kMostBytes = 64 * 1024;

[[nodiscard]] bool is_picture(int picture) noexcept {
    return picture >= 0 && picture < static_cast<int>(cube::teach::kPictureCount);
}

[[nodiscard]] bool is_ticked(const Learner& learner, LessonId lesson) noexcept {
    return (learner.ticked & (1U << static_cast<unsigned>(lesson))) != 0U;
}

// The lesson a person is up to: the first one not ticked, from the lesson they
// last had open and round to the start of its course. Nothing when every lesson
// of that course is ticked.
[[nodiscard]] std::optional<LessonId> up_to(const Learner& learner) noexcept {
    const auto lessons = cube::teach::lessons_of(cube::teach::course_of(learner.last));
    const auto at =
        static_cast<std::size_t>(std::ranges::find(lessons, learner.last) - lessons.begin());
    for (std::size_t i = 0; i < lessons.size(); ++i) {
        const LessonId lesson = lessons[(at + i) % lessons.size()];
        if (!is_ticked(learner, lesson)) {
            return lesson;
        }
    }
    return std::nullopt;
}

[[nodiscard]] QVariantMap to_map(const Learner& learner, bool picture_chosen) {
    const std::optional<LessonId> next = up_to(learner);
    return QVariantMap{
        {QStringLiteral("id"), static_cast<int>(learner.id)},
        {QStringLiteral("picture"), static_cast<int>(learner.picture)},
        {QStringLiteral("name"), QString::fromStdString(learner.name)},
        {QStringLiteral("ticked"), static_cast<int>(learner.ticked)},
        {QStringLiteral("last"), static_cast<int>(learner.last)},
        {QStringLiteral("readAloud"), learner.read_aloud},
        {QStringLiteral("pictureChosen"), picture_chosen},
        {QStringLiteral("upTo"), static_cast<int>(next.value_or(learner.last))},
        {QStringLiteral("finished"), !next.has_value()},
    };
}

[[nodiscard]] std::string kept_name(const QString& name) {
    return cube::teach::tidy_name(name.trimmed().toStdString());
}

}  // namespace

LearnerStore::Place LearnerStore::thisDevice() {
    const auto info = cube::platform::platform_info::current();
    Place place{.kind = info.device_kind, .file = {}};
    if (info.files_survive_restart) {
        // Beside the history, in the folder that works out for itself.
        if (const QString history = SolveHistory::defaultFile(); !history.isEmpty()) {
            place.file = QFileInfo(history).dir().filePath(QLatin1String(kFileName));
        }
    }
    return place;
}

LearnerStore::LearnerStore(QObject* parent) : LearnerStore(thisDevice(), parent) {}

LearnerStore::LearnerStore(Place place, QObject* parent)
    : QObject(parent), place_(std::move(place)) {
    load();
}

void LearnerStore::open(Place place) {
    const bool another_kind = place.kind != place_.kind;
    place_ = std::move(place);
    load();
    if (another_kind) {
        emit deviceKindChanged();
    }
    announce();
}

void LearnerStore::forgetEveryone() {
    QSettings settings;
    for (const char* key : {kRecordsKey, kUnreadableKey, kCurrentKey, kNoPictureKey}) {
        settings.remove(QLatin1String(key));
    }
    if (!place_.file.isEmpty()) {
        QFile::remove(place_.file);
    }
    load();
    announce();
}

void LearnerStore::load() {
    learners_.clear();
    arrived_ = false;
    asked_ = 0;
    request_.clear();

    if (const QByteArray text = readRecords(); !text.isEmpty()) {
        auto read = cube::teach::read_learners(
            std::string_view(text.constData(), static_cast<std::size_t>(text.size())));
        if (read.has_value()) {
            learners_ = std::move(*read);
        } else {
            setAside(text);
        }
    }

    const QSettings settings;
    if (learners_.empty()) {
        // The first time. Nothing is written until something happens.
        learners_.push_back(Learner{.id = 1});
        no_picture_ = 1;
    } else {
        no_picture_ = settings.value(QLatin1String(kNoPictureKey)).toUInt();
    }
    current_ = settings.value(QLatin1String(kCurrentKey)).toUInt();
    if (find(current_) == nullptr) {
        current_ = learners_.front().id;
    }
}

QByteArray LearnerStore::readRecords() const {
    if (place_.file.isEmpty()) {
        return QSettings().value(QLatin1String(kRecordsKey)).toString().toUtf8();
    }
    QFile file(place_.file);
    if (!file.open(QIODevice::ReadOnly)) {
        return {};
    }
    return file.read(kMostBytes);
}

void LearnerStore::setAside(const QByteArray& text) const {
    qWarning("The learner records could not be read, and have been set aside");
    if (place_.file.isEmpty()) {
        QSettings().setValue(QLatin1String(kUnreadableKey), QString::fromUtf8(text));
        return;
    }
    const QString aside = place_.file + QLatin1String(".unreadable");
    QFile::remove(aside);
    QFile::rename(place_.file, aside);
}

void LearnerStore::save() const {
    const std::string text = cube::teach::write_learners(learners_);
    QSettings settings;
    settings.setValue(QLatin1String(kCurrentKey), current_);
    settings.setValue(QLatin1String(kNoPictureKey), no_picture_);
    if (place_.file.isEmpty()) {
        settings.setValue(QLatin1String(kRecordsKey), QString::fromStdString(text));
        return;
    }
    QDir().mkpath(QFileInfo(place_.file).absolutePath());
    // The old file stays whole until the new one is complete.
    QSaveFile file(place_.file);
    const auto size = static_cast<qint64>(text.size());
    if (!file.open(QIODevice::WriteOnly) || file.write(text.data(), size) != size ||
        !file.commit()) {
        qWarning("The learner records could not be written");
    }
}

void LearnerStore::announce() {
    emit learnersChanged();
    emit currentChanged();
}

cube::teach::Learner* LearnerStore::find(std::uint32_t id) {
    const auto found = std::ranges::find(learners_, id, &Learner::id);
    return found == learners_.end() ? nullptr : &*found;
}

const cube::teach::Learner* LearnerStore::find(std::uint32_t id) const {
    const auto found = std::ranges::find(learners_, id, &Learner::id);
    return found == learners_.end() ? nullptr : &*found;
}

std::uint32_t LearnerStore::unusedId() const {
    std::uint32_t id = 1;
    while (find(id) != nullptr) {
        ++id;
    }
    return id;
}

QString LearnerStore::deviceKind() const {
    switch (place_.kind) {
        case DeviceKind::one_person:
            return QStringLiteral("onePerson");
        case DeviceKind::family:
            return QStringLiteral("family");
        case DeviceKind::visitor:
            break;
    }
    return QStringLiteral("visitor");
}

QString LearnerStore::opensOn() const {
    const Learner& learner = currentLearner();
    const bool alone = learners_.size() == 1;
    switch (place_.kind) {
        case DeviceKind::one_person:
            break;
        case DeviceKind::family:
            // The first time, and until there is something to tell people apart
            // by, nothing stands between a person and the lessons.
            if (!alone || learner.id != no_picture_ || learner.ticked != 0) {
                return QStringLiteral("cards");
            }
            break;
        case DeviceKind::visitor:
            if (showsCards()) {
                return QStringLiteral("cards");
            }
            if (arrived_) {
                break;
            }
            // Coming back to something is asked about: carry on, or start fresh.
            if (learner.ticked != 0 || learner.last != LessonId::Meet3) {
                return QStringLiteral("cards");
            }
            return QStringLiteral("lesson");
    }
    return QStringLiteral("path");
}

QVariantList LearnerStore::learners() const {
    QVariantList list;
    list.reserve(static_cast<qsizetype>(learners_.size()));
    for (const Learner& learner : learners_) {
        list.append(to_map(learner, learner.id != no_picture_));
    }
    return list;
}

QVariantMap LearnerStore::current() const {
    return to_map(currentLearner(), current_ != no_picture_);
}

bool LearnerStore::showsCards() const {
    switch (place_.kind) {
        case DeviceKind::one_person:
            return false;
        case DeviceKind::family:
            return true;
        case DeviceKind::visitor:
            break;
    }
    return learners_.size() > 1 || learners_.front().id != no_picture_;
}

bool LearnerStore::canAdd() const {
    return learners_.size() < cube::teach::kLearnerLimit;
}

bool LearnerStore::wantsPicture() const {
    return showsCards() && current_ == no_picture_ && current_ != asked_ &&
           currentLearner().ticked != 0;
}

const cube::teach::Learner& LearnerStore::currentLearner() const {
    return *find(current_);
}

void LearnerStore::update(const cube::teach::Learner& learner) {
    Learner* const kept = find(learner.id);
    if (kept == nullptr) {
        return;
    }
    const bool just_arrived = !std::exchange(arrived_, true);
    if (*kept != learner) {
        *kept = learner;
        save();
        announce();
    } else if (just_arrived) {
        emit learnersChanged();
    }
}

int LearnerStore::add(int picture, const QString& name) {
    if (!is_picture(picture) || !canAdd()) {
        return 0;
    }
    const std::uint32_t id = unusedId();
    learners_.push_back(
        Learner{.id = id, .picture = static_cast<std::uint8_t>(picture), .name = kept_name(name)});
    // The card nobody chose a picture for must not look like the new one.
    if (Learner* const other = find(no_picture_); other != nullptr && other->picture == picture) {
        other->picture = static_cast<std::uint8_t>((picture + 1) % cube::teach::kPictureCount);
    }
    current_ = id;
    arrived_ = true;
    save();
    announce();
    return static_cast<int>(id);
}

bool LearnerStore::select(int id) {
    if (find(static_cast<std::uint32_t>(id)) == nullptr) {
        return false;
    }
    current_ = static_cast<std::uint32_t>(id);
    arrived_ = true;
    save();
    announce();
    return true;
}

bool LearnerStore::remove(int id) {
    const auto gone = static_cast<std::uint32_t>(id);
    if (find(gone) == nullptr) {
        return false;
    }
    std::erase_if(learners_, [gone](const Learner& learner) { return learner.id == gone; });
    if (no_picture_ == gone) {
        no_picture_ = 0;
    }
    if (asked_ == gone) {
        asked_ = 0;
    }
    if (learners_.empty()) {
        no_picture_ = unusedId();
        learners_.push_back(Learner{.id = no_picture_});
        arrived_ = false;
    }
    if (current_ == gone) {
        current_ = learners_.front().id;
    }
    save();
    announce();
    return true;
}

bool LearnerStore::setPicture(int picture, const QString& name) {
    if (!is_picture(picture)) {
        return false;
    }
    Learner& learner = *find(current_);
    learner.picture = static_cast<std::uint8_t>(picture);
    learner.name = kept_name(name);
    if (no_picture_ == current_) {
        no_picture_ = 0;
    }
    save();
    announce();
    return true;
}

void LearnerStore::startAgain() {
    Learner& learner = *find(current_);
    learner.ticked = 0;
    learner.last = LessonId::Meet3;
    arrived_ = true;
    save();
    announce();
}

void LearnerStore::request(const QString& what) {
    request_ = what;
    // Asked once: someone who backs out of picking a picture is not asked again
    // until next time. The menu still offers it.
    if (what == QLatin1String("picture")) {
        asked_ = current_;
        emit learnersChanged();
    }
}

QString LearnerStore::takeRequest() {
    return std::exchange(request_, QString());
}

}  // namespace cube::app
