// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
#include "controllers/profiler_switch.hpp"

#include <cube/profile/session.hpp>
#include <cube/profiling.hpp>

#include <QVariant>
#include <QtGlobal>

namespace cube::app {

ProfilerSwitch::ProfilerSwitch(QObject* parent)
    : QObject(parent),
      enabled_(saved(QSettings()).value_or(cube::profile::build_default_on())),
      enabled_at_launch_(enabled_) {}

std::optional<bool> ProfilerSwitch::saved(const QSettings& store) {
    const QVariant value = store.value(QLatin1String(kSettingsKey));
    if (!value.isValid()) {
        return std::nullopt;
    }
    return value.toBool();
}

QString ProfilerSwitch::listeningAddress() {
    return QStringLiteral("127.0.0.1:") +
           qEnvironmentVariable("TRACY_PORT", QStringLiteral("8086"));
}

bool ProfilerSwitch::available() const noexcept {
    return cube::profiling::enabled && !cube::profiling::to_recorder;
}

QString ProfilerSwitch::address() const {
    return available() && cube::profiling::active() ? listeningAddress() : QString();
}

void ProfilerSwitch::setEnabled(bool enabled) {
    if (enabled == enabled_) {
        return;
    }
    enabled_ = enabled;
    QSettings store;
    store.setValue(QLatin1String(kSettingsKey), enabled_);
    // At once: a person who has just been told to restart may end the app
    // from the system's app switcher, where nothing is written on the way out.
    store.sync();
    emit enabledChanged();
}

}  // namespace cube::app
