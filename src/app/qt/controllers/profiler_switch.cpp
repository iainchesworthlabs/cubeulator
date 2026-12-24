// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
#include "controllers/profiler_switch.hpp"

#include "controllers/network_addresses.hpp"

#include <cube/profile/session.hpp>
#include <cube/profiling.hpp>

#include <QVariant>
#include <QtGlobal>

#include <utility>

namespace cube::app {

ProfilerHooks program_profiler() {
    return {
        .available = [] { return cube::profiling::enabled && !cube::profiling::to_recorder; },
        .start = [] { cube::profiling::start(); },
        .started = [] { return !cube::profiling::to_recorder && cube::profiling::active(); },
        .connected = [] { return cube::profiling::connected(); },
        .listen_again = [] { cube::profiling::listen_again(); },
        .addresses = &ProfilerSwitch::listeningAddresses,
    };
}

ProfilerSwitch::ProfilerSwitch(QObject* parent)
    : QObject(parent),
      profiler_(program_profiler()),
      enabled_(saved(QSettings()).value_or(cube::profile::build_default_on())),
      wait_next_launch_(QSettings().value(QLatin1String(kWaitKey)).toBool()) {}

std::optional<bool> ProfilerSwitch::saved(const QSettings& store) {
    const QVariant value = store.value(QLatin1String(kSettingsKey));
    if (!value.isValid()) {
        return std::nullopt;
    }
    return value.toBool();
}

bool ProfilerSwitch::takeWait(QSettings& store) {
    const bool wait = store.value(QLatin1String(kWaitKey)).toBool();
    if (wait) {
        store.remove(QLatin1String(kWaitKey));
        store.sync();
    }
    return wait;
}

QStringList ProfilerSwitch::listeningAddresses() {
    const QString port = qEnvironmentVariable("TRACY_PORT", QStringLiteral("8086"));
    const QStringList hosts =
        onNetwork() ? device_addresses() : QStringList{QStringLiteral("127.0.0.1")};
    QStringList addresses;
    for (const QString& host : hosts) {
        // An IPv6 address needs its brackets for the port to be told from it.
        addresses.push_back(
            (host.contains(QLatin1Char(':')) ? QStringLiteral("[%1]:%2") : QStringLiteral("%1:%2"))
                .arg(host, port));
    }
    return addresses;
}

void ProfilerSwitch::setProfiler(ProfilerHooks profiler) {
    profiler_ = std::move(profiler);
    refresh();
}

bool ProfilerSwitch::available() const {
    return profiler_.available();
}

bool ProfilerSwitch::listed() const {
    return available() && cube::profile::build_default_on();
}

bool ProfilerSwitch::onNetwork() noexcept {
    return !cube::profile::loopback_only();
}

QString ProfilerSwitch::status() const {
    if (!profiler_.started()) {
        return QStringLiteral("off");
    }
    if (stopping_) {
        return QStringLiteral("stopping");
    }
    return profiler_.connected() ? QStringLiteral("connected") : QStringLiteral("listening");
}

QString ProfilerSwitch::address() const {
    return profiler_.started() ? profiler_.addresses().join(QStringLiteral(", ")) : QString();
}

void ProfilerSwitch::setEnabled(bool enabled) {
    if (enabled == enabled_) {
        return;
    }
    enabled_ = enabled;
    stopping_ = !enabled_ && profiler_.started();
    QSettings store;
    store.setValue(QLatin1String(kSettingsKey), enabled_);
    // At once: a person may end the app from the system's app switcher, where
    // nothing is written on the way out.
    store.sync();
    const bool starts = enabled_ && available() && !profiler_.started();
    if (starts) {
        profiler_.start();
    }
    emit enabledChanged();
    refresh();
    if (starts) {
        emit started();
    }
}

void ProfilerSwitch::setWaitNextLaunch(bool wait) {
    if (wait == wait_next_launch_) {
        return;
    }
    wait_next_launch_ = wait;
    QSettings store;
    if (wait) {
        store.setValue(QLatin1String(kWaitKey), true);
    } else {
        store.remove(QLatin1String(kWaitKey));
    }
    store.sync();
    emit waitNextLaunchChanged();
}

void ProfilerSwitch::refresh() {
    const QString now = status();
    const QString where = address();
    if (now != seen_status_ || where != seen_address_) {
        seen_status_ = now;
        seen_address_ = where;
        emit statusChanged();
    }
}

void ProfilerSwitch::setApplicationState(Qt::ApplicationState state) {
    // Inactive is not away: a notification or the control centre is over the
    // app, which is still running.
    if (state == Qt::ApplicationSuspended || state == Qt::ApplicationHidden) {
        away_ = true;
    } else if (state == Qt::ApplicationActive && away_) {
        away_ = false;
        if (profiler_.started()) {
            profiler_.listen_again();
        }
    }
}

}  // namespace cube::app
