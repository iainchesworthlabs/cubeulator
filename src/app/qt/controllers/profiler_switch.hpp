// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once

#include <QObject>
#include <QSettings>
#include <QString>
#include <QStringList>

#include <chrono>
#include <functional>
#include <optional>

namespace cube::app {

// The profiler as the Developer screen drives it. A test gives one of its own,
// which opens no port.
struct ProfilerHooks {
    std::function<bool()> available;
    std::function<void()> start;
    std::function<bool()> started;
    std::function<bool()> connected;
    std::function<void()> listen_again;
    // Where a profiler connects to it, with the port, once it is started.
    std::function<QStringList()> addresses;
};

// This process's own Tracy client (cube/profiling.hpp).
[[nodiscard]] ProfilerHooks program_profiler();

// The Developer screen, under About (docs/profiling.md): the switch that starts
// the profiler, now and with every later start; what the profiler is doing and
// where to connect to it; and the switch that has the next start wait for a
// connection. main() reads both when it starts (cube/profile/session.hpp),
// where the command line and the environment outrank them.
//
// Whether to profile is stored only once somebody has changed it: until then
// the build's own default stands, which is on in a Debug build. Waiting is for
// one start: main() takes it out of the store as it reads it.
class ProfilerSwitch : public QObject {
    Q_OBJECT

    // This build has a Tracy client to start: every desktop build and the
    // iPhone and iPad one. The browser's and Android's have none.
    Q_PROPERTY(bool available READ available CONSTANT)
    // About lists the Developer screen without being asked: a build that
    // profiles by default. The others wait for five presses of the version.
    Q_PROPERTY(bool listed READ listed CONSTANT)
    // A computer on the same network can connect, not only this one. A fact of
    // how the client was built (cube::profile::loopback_only).
    Q_PROPERTY(bool onNetwork READ onNetwork CONSTANT)
    // Whether the profiler starts with the app, unless a start's command line
    // or environment says otherwise.
    Q_PROPERTY(bool enabled READ enabled WRITE setEnabled NOTIFY enabledChanged)
    // "off", "listening", "connected", or "stopping": switched off, and running
    // until the app is closed.
    Q_PROPERTY(QString status READ status NOTIFY statusChanged)
    // Where a profiler connects to this process, or empty when it is not being
    // profiled or is on no network.
    Q_PROPERTY(QString address READ address NOTIFY statusChanged)
    // The next start, and only that one, starts the profiler and waits for a
    // connection before it builds anything.
    Q_PROPERTY(bool waitNextLaunch READ waitNextLaunch WRITE setWaitNextLaunch NOTIFY
                   waitNextLaunchChanged)
    // How long it waits at most.
    Q_PROPERTY(int waitSeconds READ waitSeconds CONSTANT)

public:
    explicit ProfilerSwitch(QObject* parent = nullptr);

    // The keys in the application's QSettings.
    static constexpr const char* kSettingsKey = "developer/profile";
    static constexpr const char* kWaitKey = "developer/profile-wait";

    // Long enough to press Connect on a computer, and well inside the time iOS
    // gives an app to start before it ends it - which the half minute of
    // --profile-wait is not.
    static constexpr std::chrono::seconds kWait{10};

    // What `store` says, or nullopt when nobody has changed the switch.
    [[nodiscard]] static std::optional<bool> saved(const QSettings& store);
    // Whether this start is to wait, taken out of `store` as it is read: a
    // start that ends badly must not leave every later one waiting.
    [[nodiscard]] static bool takeWait(QSettings& store);
    // Where Tracy's client listens once it is started, on TRACY_PORT or its
    // default: the loopback address, or this device's addresses on its networks
    // where the client was built to be reached from them.
    [[nodiscard]] static QStringList listeningAddresses();

    // Replaces the profiler this drives.
    void setProfiler(ProfilerHooks profiler);

    [[nodiscard]] bool available() const;
    [[nodiscard]] bool listed() const;
    [[nodiscard]] static bool onNetwork() noexcept;
    [[nodiscard]] bool enabled() const noexcept { return enabled_; }
    [[nodiscard]] QString status() const;
    [[nodiscard]] QString address() const;
    [[nodiscard]] bool waitNextLaunch() const noexcept { return wait_next_launch_; }
    [[nodiscard]] static int waitSeconds() noexcept { return static_cast<int>(kWait.count()); }

    // On starts the profiler now, as well as with every later start. Off is for
    // the next start: Tracy cannot be stopped while threads may write to it.
    void setEnabled(bool enabled);
    void setWaitNextLaunch(bool wait);

    // Looks at the profiler again. The screen asks every second while it shows:
    // Tracy says nothing when a profiler connects, and a device changes network.
    Q_INVOKABLE void refresh();

    // The application came to the front or left it. iOS takes the port of an
    // app it suspends, so coming back opens it again.
    void setApplicationState(Qt::ApplicationState state);

signals:
    void enabledChanged();
    void statusChanged();
    void waitNextLaunchChanged();
    // The switch has just started the profiler. What only a profiled process
    // has (the render zones) is main()'s to add.
    void started();

private:
    ProfilerHooks profiler_;
    bool enabled_ = false;
    // Turned off in this run. A profiler that --profile or Wait for Tracy
    // started while the switch was off is not stopping: it says where it is.
    bool stopping_ = false;
    bool wait_next_launch_ = false;
    bool away_ = false;
    QString seen_status_;
    QString seen_address_;
};

}  // namespace cube::app
