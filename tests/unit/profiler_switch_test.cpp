// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
// Settings > Developer > Profile with Tracy: what it keeps for the next launch
// to read (docs/profiling.md). Which of the switches wins is
// profiling_test.cpp's.
#include <catch2/catch_test_macros.hpp>

#include "controllers/profiler_switch.hpp"

#include <cube/profile/session.hpp>
#include <cube/profiling.hpp>

#include <QObject>
#include <QSettings>
#include <QString>

#include <optional>

using cube::app::ProfilerSwitch;

namespace {

// The store is this process's own (qt_test_main.cpp); each case starts and
// ends with the switch never touched.
struct UntouchedSwitch {
    UntouchedSwitch() { forget(); }
    ~UntouchedSwitch() { forget(); }
    UntouchedSwitch(const UntouchedSwitch&) = delete;
    UntouchedSwitch& operator=(const UntouchedSwitch&) = delete;
    UntouchedSwitch(UntouchedSwitch&&) = delete;
    UntouchedSwitch& operator=(UntouchedSwitch&&) = delete;

    static void forget() { QSettings().remove(QLatin1String(ProfilerSwitch::kSettingsKey)); }
};

}  // namespace

TEST_CASE("the profiler switch shows the build's default until it is changed", "[profiler]") {
    const UntouchedSwitch untouched;
    const ProfilerSwitch profiler;
    CHECK(profiler.enabled() == cube::profile::build_default_on());
    CHECK_FALSE(profiler.restartNeeded());
    // Looking at it stores nothing, so a later build's default still counts.
    CHECK(ProfilerSwitch::saved(QSettings()) == std::nullopt);
}

TEST_CASE("the profiler switch is kept for the next launch", "[profiler]") {
    const UntouchedSwitch untouched;
    ProfilerSwitch profiler;
    const bool before = profiler.enabled();
    int changes = 0;
    QObject::connect(&profiler, &ProfilerSwitch::enabledChanged, [&changes]() { ++changes; });

    profiler.setEnabled(before);
    CHECK(changes == 0);

    profiler.setEnabled(!before);
    CHECK(changes == 1);
    CHECK(profiler.restartNeeded());
    CHECK(ProfilerSwitch::saved(QSettings()) == std::optional<bool>(!before));

    // The next launch has it, and has nothing to restart for.
    const ProfilerSwitch next;
    CHECK(next.enabled() == !before);
    CHECK_FALSE(next.restartNeeded());

    // Put back: this launch is as it was, and the choice is still a choice.
    profiler.setEnabled(before);
    CHECK_FALSE(profiler.restartNeeded());
    CHECK(ProfilerSwitch::saved(QSettings()) == std::optional<bool>(before));
}

TEST_CASE("the profiler switch is offered only where there is a Tracy client", "[profiler]") {
    const ProfilerSwitch profiler;
    CHECK(profiler.available() == (cube::profiling::enabled && !cube::profiling::to_recorder));
    // This binary never starts one, so there is nowhere to connect to.
    CHECK(profiler.address().isEmpty());
    CHECK(ProfilerSwitch::listeningAddress().startsWith(QStringLiteral("127.0.0.1:")));
}
