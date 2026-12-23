// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once

#include <QObject>
#include <QSettings>
#include <QString>

#include <optional>

namespace cube::app {

// Settings > Developer > Profile with Tracy (docs/profiling.md): whether the
// next launch starts the profiler. Tracy's client can only be started before
// the threads it is to name exist, so this writes a setting that main() reads
// and never starts or stops anything itself. The command line and the
// environment outrank it (cube/profile/session.hpp).
//
// The setting is stored only once somebody has changed it: until then the
// build's own default stands, which is on in a Debug build.
class ProfilerSwitch : public QObject {
    Q_OBJECT

    // This build has a Tracy client to start. False on the web, and in every
    // phone build but the profiling one: the rows are not shown there.
    Q_PROPERTY(bool available READ available CONSTANT)
    // What the next launch does, unless its command line or environment says
    // otherwise.
    Q_PROPERTY(bool enabled READ enabled WRITE setEnabled NOTIFY enabledChanged)
    // `enabled` is not what it was when this launch began, so a restart is
    // needed for it to count.
    Q_PROPERTY(bool restartNeeded READ restartNeeded NOTIFY enabledChanged)
    // Where a profiler connects to this process, or empty when it is not
    // being profiled. Fixed at launch.
    Q_PROPERTY(QString address READ address CONSTANT)

public:
    explicit ProfilerSwitch(QObject* parent = nullptr);

    // The key in the application's QSettings.
    static constexpr const char* kSettingsKey = "developer/profile";

    // What `store` says, or nullopt when nobody has changed the switch.
    [[nodiscard]] static std::optional<bool> saved(const QSettings& store);
    // Where Tracy's client listens once it is started: loopback only, on
    // TRACY_PORT or its default.
    [[nodiscard]] static QString listeningAddress();

    [[nodiscard]] bool available() const noexcept;
    [[nodiscard]] bool enabled() const noexcept { return enabled_; }
    [[nodiscard]] bool restartNeeded() const noexcept { return enabled_ != enabled_at_launch_; }
    [[nodiscard]] QString address() const;

    void setEnabled(bool enabled);

signals:
    void enabledChanged();

private:
    bool enabled_ = false;
    bool enabled_at_launch_ = false;
};

}  // namespace cube::app
