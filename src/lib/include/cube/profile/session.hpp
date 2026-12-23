// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once

// The run-time switch for the Tracy profiler: whether this process starts it.
//
// A build with Tracy in it (CUBEULATOR_ENABLE_TRACY, on by default on the
// desktop) has the client linked but dormant - the overlay tracy port is built
// for manual lifetime, so nothing starts, listens or broadcasts until
// cube::profiling::start() runs (cube/profiling.hpp). This is the one place
// that decides whether it does:
//
//   1. the command line:  --profile  /  --no-profile  (the last one wins)
//                         --profile-wait  starts it and also waits for a
//                         profiler to connect before the application goes on
//   2. the environment:   CUBEULATOR_PROFILE = 1 | true | on | yes   (start)
//                                              0 | false | off | no  (do not)
//                                              wait   (start, and wait)
//   3. the saved setting: About > Developer > Profile with Tracy, when the
//      person has ever changed it (the application reads its own store), and
//      Wait for Tracy, which starts it and waits, for one launch
//   4. the build's default: on in a Debug build, off in every other (the
//      CUBEULATOR_TRACY_AUTOSTART CMake option; docs/profiling.md)
//
// so a Debug build profiles without being asked and a Release build never does
// unless someone turns the switch on, sets the variable or passes the flag - no
// recompile, and a shipped binary that is not asked behaves as one built
// without Tracy.
//
// The decision is a pure function so it is unit-tested without starting
// anything; Session is the RAII object main() holds for the process's life.

#include <chrono>
#include <cstdint>
#include <functional>
#include <optional>
#include <span>
#include <string_view>
#include <vector>

namespace cube::profile {

// Where the decision came from, so the application can say so in its log.
enum class switch_source : std::uint8_t { build_default, setting, environment, command_line };

struct startup_decision {
    bool enabled = false;
    switch_source source = switch_source::build_default;
    // Start, and then hold the application until a profiler has connected
    // (Session::wait_for_profiler): Tracy records from the moment a profiler
    // connects, so what happens before - the start-up zones - is lost to a
    // profiler that is attached by hand a second after launch.
    bool wait = false;

    friend bool operator==(const startup_decision&, const startup_decision&) = default;
};

// The environment variable and the two flags, as the documentation spells them.
inline constexpr const char* environment_variable = "CUBEULATOR_PROFILE";
inline constexpr std::string_view enable_flag = "--profile";
inline constexpr std::string_view disable_flag = "--no-profile";
inline constexpr std::string_view wait_flag = "--profile-wait";

// What the build was configured to do when nobody says: true in a Debug
// build (CUBEULATOR_TRACY_AUTOSTART=AUTO), or whatever the option forced.
[[nodiscard]] bool build_default_on() noexcept;

// Whether the client, once started, can be reached from this device alone: true
// on the desktop. The iPhone and iPad build's can be reached over the local
// network, because nothing on the device could connect to it (docs/profiling.md).
[[nodiscard]] bool loopback_only() noexcept;

// `environment` is the variable's value, or nullptr when it is unset;
// `arguments` is argv[1..]; `setting` is the saved setting, or nullopt when
// nobody has changed it (or the program has none); `setting_waits` is the saved
// request to wait, which starts the profiler whatever `setting` says. An empty
// or unrecognised value of the variable is ignored, so a typo falls back to the
// setting or the build's default and does not silently start (or stop) a
// profiler.
[[nodiscard]] startup_decision decide_startup(bool default_on, const char* environment,
                                              std::span<const std::string_view> arguments,
                                              std::optional<bool> setting = std::nullopt,
                                              bool setting_waits = false) noexcept;

// Polls `ready` every `poll` until it is true or `timeout` has passed; returns
// whether it was. The waiting in wait_for_profiler, separated so that a test
// can drive it with a clock of its own choosing.
struct wait_policy {
    std::chrono::milliseconds timeout;
    std::chrono::milliseconds poll;
};
[[nodiscard]] bool wait_until(const std::function<bool()>& ready, const wait_policy& policy);

// argv[1..] as the views decide_startup takes. The environment is read by the
// caller (Qt's qgetenv in the application, std::getenv in a test binary), so
// that this library has no <cstdlib> getenv for MSVC to call unsafe.
[[nodiscard]] std::vector<std::string_view> arguments_of(int argc, const char* const* argv);

// Holds the profiler for the life of the process: starts it if the decision is
// to, and flushes and stops it at the end, whoever started it - the switch on
// the Developer screen can, later on. Declare it first in main() so it is
// destroyed after every worker thread has been joined (no thread can then be
// inside a zone when the client is torn down).
class Session {
public:
    explicit Session(startup_decision decision) noexcept;
    ~Session();

    Session(const Session&) = delete;
    Session& operator=(const Session&) = delete;
    Session(Session&&) = delete;
    Session& operator=(Session&&) = delete;

    // The profiler is running now.
    [[nodiscard]] bool running() const noexcept;
    [[nodiscard]] const startup_decision& decision() const noexcept { return decision_; }

    // Blocks until a profiler has connected, or `timeout` has passed so that a
    // user is never left with a window that does not open. Returns whether one
    // connected; false at once if the profiler is not running.
    [[nodiscard]] bool wait_for_profiler(std::chrono::milliseconds timeout) const;

private:
    startup_decision decision_;
};

}  // namespace cube::profile
