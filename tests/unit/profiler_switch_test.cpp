// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
// About > Developer: what its two switches do now and keep for the next start
// to read (docs/profiling.md). Which of the switches wins is
// profiling_test.cpp's. The profiler is a stand-in, so nothing listens on the
// machine that runs the tests, but for the one case that is about listening.
#include <catch2/catch_test_macros.hpp>

#include "controllers/profiler_switch.hpp"

#include <cube/profile/session.hpp>
#include <cube/profiling.hpp>

#include <QHostAddress>
#include <QObject>
#include <QSettings>
#include <QString>
#include <QStringList>
#include <QTcpServer>
#include <QTcpSocket>

#include <chrono>
#include <format>
#include <optional>
#include <string>
#include <thread>

using cube::app::ProfilerSwitch;

namespace {

// The store is this process's own (qt_test_main.cpp); each case starts and
// ends with the switches never touched.
struct UntouchedSwitch {
    UntouchedSwitch() { forget(); }
    ~UntouchedSwitch() { forget(); }
    UntouchedSwitch(const UntouchedSwitch&) = delete;
    UntouchedSwitch& operator=(const UntouchedSwitch&) = delete;
    UntouchedSwitch(UntouchedSwitch&&) = delete;
    UntouchedSwitch& operator=(UntouchedSwitch&&) = delete;

    static void forget() {
        QSettings store;
        store.remove(QLatin1String(ProfilerSwitch::kSettingsKey));
        store.remove(QLatin1String(ProfilerSwitch::kWaitKey));
    }
};

// A profiler that opens nothing.
struct StandIn {
    bool available = true;
    bool started = false;
    bool connected = false;
    int starts = 0;
    int listens = 0;
    QStringList addresses{"192.0.2.78:8086"};

    cube::app::ProfilerHooks hooks() {
        return {
            .available = [this] { return available; },
            .start =
                [this] {
                    started = true;
                    ++starts;
                },
            .started = [this] { return started; },
            .connected = [this] { return connected; },
            .listen_again = [this] { ++listens; },
            .addresses = [this] { return addresses; },
        };
    }
};

// One try at a connection to this port of the loopback interface.
struct Connection {
    bool made = false;
    // The two ends' ports, or the error, for a check that fails to show.
    std::string what;
};

Connection connection_to(quint16 port) {
    constexpr int kWaitMs = 2000;
    QTcpSocket socket;
    // A socket can be given the very port it asks for as its own, and is then
    // connected to itself: nobody has answered. Its own port is chosen first, so
    // that such a socket is put away and does not keep the port from Tracy.
    const bool has_port = socket.bind(QHostAddress(QHostAddress::LocalHost), 0);
    if (has_port && socket.localPort() == port) {
        return {.made = false, .what = std::format("connection to port {}: to itself", port)};
    }
    socket.connectToHost(QHostAddress(QHostAddress::LocalHost), port);
    const bool connected = socket.waitForConnected(kWaitMs);
    const bool to_itself = connected && socket.localPort() == port;
    return {
        .made = connected && !to_itself,
        .what = std::format("connection to port {}: {}, local port {}, peer port {}", port,
                            connected ? std::string{to_itself ? "to itself" : "made"}
                                      : socket.errorString().toStdString(),
                            socket.localPort(), socket.peerPort()),
    };
}

// Who has this port: nobody, if it can be taken, or else why it cannot. The two
// addresses are the two that Tracy's client listens on (one, where the build
// keeps it to this device), and some systems let one be taken while another
// socket has the other.
std::string holder_of(quint16 port) {
    for (const auto address : {QHostAddress::LocalHost, QHostAddress::Any}) {
        QTcpServer server;
        if (!server.listen(QHostAddress(address), port)) {
            return std::format("{} port {}: {}", QHostAddress(address).toString().toStdString(),
                               port, server.errorString().toStdString());
        }
    }
    return "nobody";
}

}  // namespace

TEST_CASE("the profiler switch shows the build's default until it is changed", "[profiler]") {
    const UntouchedSwitch untouched;
    StandIn stand_in;
    ProfilerSwitch profiler;
    profiler.setProfiler(stand_in.hooks());
    CHECK(profiler.enabled() == cube::profile::build_default_on());
    CHECK(profiler.status() == "off");
    CHECK(profiler.address().isEmpty());
    // Looking at it starts nothing, and stores nothing, so a later build's
    // default still counts.
    CHECK(stand_in.starts == 0);
    CHECK(ProfilerSwitch::saved(QSettings()) == std::nullopt);
}

TEST_CASE("the profiler switch starts the profiler now, and is kept for every later start",
          "[profiler]") {
    const UntouchedSwitch untouched;
    QSettings().setValue(QLatin1String(ProfilerSwitch::kSettingsKey), false);
    StandIn stand_in;
    ProfilerSwitch profiler;
    profiler.setProfiler(stand_in.hooks());
    int changes = 0;
    int starts = 0;
    QObject::connect(&profiler, &ProfilerSwitch::enabledChanged, [&changes]() { ++changes; });
    QObject::connect(&profiler, &ProfilerSwitch::started, [&starts]() { ++starts; });

    profiler.setEnabled(false);
    CHECK(changes == 0);

    profiler.setEnabled(true);
    CHECK(changes == 1);
    CHECK(starts == 1);
    CHECK(stand_in.starts == 1);
    CHECK(profiler.status() == "listening");
    CHECK(profiler.address() == "192.0.2.78:8086");
    CHECK(ProfilerSwitch::saved(QSettings()) == std::optional<bool>(true));
    CHECK(ProfilerSwitch().enabled());

    // Off is for the next start: the profiler cannot stop while the app runs.
    profiler.setEnabled(false);
    CHECK(profiler.status() == "stopping");
    CHECK(ProfilerSwitch::saved(QSettings()) == std::optional<bool>(false));

    // On again finds it still running.
    profiler.setEnabled(true);
    CHECK(profiler.status() == "listening");
    CHECK(stand_in.starts == 1);
    CHECK(starts == 1);
}

TEST_CASE("a profiler that something else started says where to connect, with the switch off",
          "[profiler]") {
    // --profile, CUBEULATOR_PROFILE and Wait for Tracy start it and leave the
    // switch as it is.
    const UntouchedSwitch untouched;
    QSettings().setValue(QLatin1String(ProfilerSwitch::kSettingsKey), false);
    StandIn stand_in;
    ProfilerSwitch profiler;
    stand_in.started = true;
    profiler.setProfiler(stand_in.hooks());
    CHECK_FALSE(profiler.enabled());
    CHECK(profiler.status() == "listening");
    CHECK(profiler.address() == "192.0.2.78:8086");
}

TEST_CASE("the profiler's status follows a connection and the network", "[profiler]") {
    const UntouchedSwitch untouched;
    QSettings().setValue(QLatin1String(ProfilerSwitch::kSettingsKey), true);
    StandIn stand_in;
    stand_in.started = true;
    ProfilerSwitch profiler;
    profiler.setProfiler(stand_in.hooks());
    int changes = 0;
    QObject::connect(&profiler, &ProfilerSwitch::statusChanged, [&changes]() { ++changes; });
    profiler.refresh();
    CHECK(changes == 0);

    stand_in.connected = true;
    profiler.refresh();
    CHECK(changes == 1);
    CHECK(profiler.status() == "connected");

    stand_in.addresses = QStringList{"192.0.2.4:8086", "198.51.100.7:8086"};
    profiler.refresh();
    CHECK(changes == 2);
    CHECK(profiler.address() == "192.0.2.4:8086, 198.51.100.7:8086");

    stand_in.addresses.clear();
    profiler.refresh();
    CHECK(changes == 3);
    CHECK(profiler.address().isEmpty());
}

TEST_CASE("coming back to the app opens the profiler's port again, if it is running",
          "[profiler]") {
    StandIn stand_in;
    ProfilerSwitch profiler;
    profiler.setProfiler(stand_in.hooks());
    profiler.setApplicationState(Qt::ApplicationSuspended);
    profiler.setApplicationState(Qt::ApplicationActive);
    CHECK(stand_in.listens == 0);

    stand_in.started = true;
    // Something was over the app, which went on running.
    profiler.setApplicationState(Qt::ApplicationInactive);
    profiler.setApplicationState(Qt::ApplicationActive);
    CHECK(stand_in.listens == 0);
    for (const auto away : {Qt::ApplicationHidden, Qt::ApplicationSuspended}) {
        profiler.setApplicationState(away);
        profiler.setApplicationState(Qt::ApplicationInactive);
        profiler.setApplicationState(Qt::ApplicationActive);
    }
    CHECK(stand_in.listens == 2);
}

TEST_CASE("waiting for a profiler is asked of one start only, and starts nothing now",
          "[profiler]") {
    const UntouchedSwitch untouched;
    QSettings store;
    CHECK_FALSE(ProfilerSwitch::takeWait(store));

    StandIn stand_in;
    ProfilerSwitch profiler;
    profiler.setProfiler(stand_in.hooks());
    CHECK_FALSE(profiler.waitNextLaunch());
    CHECK(profiler.waitSeconds() == 10);
    int changes = 0;
    QObject::connect(&profiler, &ProfilerSwitch::waitNextLaunchChanged,
                     [&changes]() { ++changes; });
    profiler.setWaitNextLaunch(false);
    CHECK(changes == 0);
    profiler.setWaitNextLaunch(true);
    CHECK(changes == 1);
    CHECK(stand_in.starts == 0);
    // It is a request of its own: the other switch is as it was.
    CHECK(ProfilerSwitch::saved(store) == std::nullopt);
    CHECK(ProfilerSwitch().waitNextLaunch());

    // The next start reads it, and the one after that finds nothing.
    CHECK(ProfilerSwitch::takeWait(store));
    CHECK_FALSE(ProfilerSwitch::takeWait(store));
    CHECK_FALSE(ProfilerSwitch().waitNextLaunch());

    // Asked for and thought better of.
    profiler.setWaitNextLaunch(false);
    profiler.setWaitNextLaunch(true);
    profiler.setWaitNextLaunch(false);
    CHECK_FALSE(ProfilerSwitch::takeWait(store));
}

TEST_CASE("a build with no Tracy client has nothing to start", "[profiler]") {
    const UntouchedSwitch untouched;
    QSettings().setValue(QLatin1String(ProfilerSwitch::kSettingsKey), false);
    StandIn stand_in;
    stand_in.available = false;
    ProfilerSwitch profiler;
    profiler.setProfiler(stand_in.hooks());
    CHECK_FALSE(profiler.available());
    CHECK_FALSE(profiler.listed());
    profiler.setEnabled(true);
    CHECK(stand_in.starts == 0);
    CHECK(profiler.status() == "off");
}

TEST_CASE("the app's own switch drives this process's Tracy client", "[profiler]") {
    const UntouchedSwitch untouched;
    const ProfilerSwitch profiler;
    CHECK(profiler.available() == (cube::profiling::enabled && !cube::profiling::to_recorder));
    CHECK(profiler.listed() == (profiler.available() && cube::profile::build_default_on()));
    CHECK(profiler.onNetwork() == !cube::profile::loopback_only());
    CHECK(profiler.status() == "off");
    CHECK(profiler.address().isEmpty());
    for (const QString& address : ProfilerSwitch::listeningAddresses()) {
        INFO(address.toStdString());
        CHECK(address.startsWith(QStringLiteral("127.0.0.1:")) == cube::profile::loopback_only());
    }
}

TEST_CASE("nothing listens until the switch is turned on, and then the profiler does",
          "[profiler]") {
    const UntouchedSwitch untouched;
    QSettings().setValue(QLatin1String(ProfilerSwitch::kSettingsKey), false);
    // A port that is free now, and not Tracy's own, which may be in use here.
    quint16 port = 0;
    {
        QTcpServer free;
        REQUIRE(free.listen(QHostAddress(QHostAddress::LocalHost), 0));
        port = free.serverPort();
    }
    const QByteArray before = qgetenv("TRACY_PORT");
    qputenv("TRACY_PORT", QByteArray::number(port));

    ProfilerSwitch profiler;
    CHECK_FALSE(cube::profiling::connected());
    CHECK(profiler.status() == "off");
    // Taking the port shows that nobody listens. That a connection fails would
    // not: it can also be made by something other than a listener.
    CHECK(holder_of(port) == "nobody");

    if (profiler.available()) {
        const cube::profile::Session session(cube::profile::startup_decision{});
        CHECK_FALSE(cube::profile::running());
        profiler.setEnabled(true);
        // The session stops at the end what the switch has started.
        CHECK(cube::profile::running());
        CHECK(profiler.address().endsWith(QStringLiteral(":%1").arg(port)));
        const auto deadline = std::chrono::steady_clock::now() + std::chrono::seconds{20};
        // Who has the port is asked only after something has answered on it:
        // that look takes the port for a moment, and Tracy's client tries a port
        // named by TRACY_PORT once. If the look has it then, nothing ever listens.
        Connection connection = connection_to(port);
        while (!connection.made && std::chrono::steady_clock::now() < deadline) {
            std::this_thread::sleep_for(std::chrono::milliseconds{50});
            connection = connection_to(port);
        }
        const std::string holder = holder_of(port);
        INFO(connection.what);
        CHECK(connection.made);
        CHECK(holder != "nobody");
    }
    CHECK(profiler.status() == "off");
    if (before.isNull()) {
        qunsetenv("TRACY_PORT");
    } else {
        qputenv("TRACY_PORT", before);
    }
}
