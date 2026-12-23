// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
#include "app_runtime.hpp"
#include "controllers/profiler_switch.hpp"
#include "controllers/scan_reading.hpp"
#include "desktop/desktop_integration.hpp"
#include "desktop/graphics_backend.hpp"
#include "interfaces/crash_handler.hpp"
#include "interfaces/graphics_probe.hpp"
#include "interfaces/platform_info.hpp"
#include "kit/bundled_fonts.hpp"
#include "qsg_log_bridge.hpp"
#include "render_profiler.hpp"

#include <cube/nxn/cube.hpp>
#include <cube/profile/session.hpp>
#include <cube/profiling.hpp>
#include <cube/solver/solver.hpp>
#include <cube/version.hpp>

#include <QCoreApplication>
#include <QGuiApplication>
#include <QMetaObject>
#include <QQuickWindow>
#include <QSettings>
#include <QThreadPool>

#include <algorithm>
#include <chrono>
#include <memory>
#include <string>
#include <vector>

namespace {

// What switched the profiler on, for the one line the application logs.
const char* profilingSwitchName(cube::profile::switch_source source) {
    switch (source) {
        case cube::profile::switch_source::command_line:
            return "--profile";
        case cube::profile::switch_source::environment:
            return "CUBEULATOR_PROFILE";
        case cube::profile::switch_source::setting:
            return "About > Developer";
        case cube::profile::switch_source::build_default:
            break;
    }
    return "this build profiles by default";
}

void announceProfiler(const char* by) {
    qInfo("Tracy profiler started (%s): connect a Tracy 0.14 profiler to %s", by,
          qPrintable(cube::app::ProfilerSwitch::listeningAddresses().join(QStringLiteral(", "))));
}

// Who this process is, for every trace: the GUI thread's name and the build's
// identity, so that a capture says which commit it measured. Called on the GUI
// thread.
void introduceToProfiler() {
    CUBE_THREAD_NAME("main");
    CUBE_APP_INFO(cube::version_details());
}

// Holds the profiler's shutdown back until the pool threads that may be inside
// a zone have finished (a solve is one): Tracy's client must not be torn down
// while a thread can still write to it. It must be destroyed while the
// QGuiApplication still exists (the global pool goes with it) and before the
// profiling Session, so main() declares it right after the application.
class ProfilerQuiesce {
public:
    explicit ProfilerQuiesce(const cube::profile::Session& session) : session_(session) {}
    ~ProfilerQuiesce() {
        if (session_.running()) {
            constexpr int kWaitMs = 5000;
            QThreadPool::globalInstance()->waitForDone(kWaitMs);
        }
    }
    ProfilerQuiesce(const ProfilerQuiesce&) = delete;
    ProfilerQuiesce& operator=(const ProfilerQuiesce&) = delete;
    ProfilerQuiesce(ProfilerQuiesce&&) = delete;
    ProfilerQuiesce& operator=(ProfilerQuiesce&&) = delete;

private:
    const cube::profile::Session& session_;
};

}  // namespace

int main(int argc, char* argv[]) {
    // The profiler comes first of all, so every thread the application starts
    // can name itself to it and the whole run is on the timeline. The Tracy
    // client linked into this binary is dormant: nothing listens and a zone is
    // one atomic load until this says otherwise - a Debug build by default, any
    // other build when About > Developer, CUBEULATOR_PROFILE or --profile
    // asks (no recompile; docs/profiling.md). Declared first so it is destroyed
    // last, after every worker has stopped. The names come before it because
    // they say which store the setting is in.
    QCoreApplication::setOrganizationName("Cubeulator");
    QCoreApplication::setApplicationName("Cubeulator");
    const QByteArray profile_environment = qgetenv(cube::profile::environment_variable);
    const auto profile_arguments = cube::profile::arguments_of(argc, argv);
    QSettings store;
    const cube::profile::Session profiling(cube::profile::decide_startup(
        cube::profile::build_default_on(),
        profile_environment.isNull() ? nullptr : profile_environment.constData(), profile_arguments,
        cube::app::ProfilerSwitch::saved(store), cube::app::ProfilerSwitch::takeWait(store)));
    if (profiling.running()) {
        cube::app::installQsgLogBridge();
        announceProfiler(profilingSwitchName(profiling.decision().source));
        if (profiling.decision().wait) {
            // Tracy records from the moment a profiler connects, so the
            // application holds here, before it builds anything, for one - and
            // for no longer than this, so that a profiler that never comes
            // costs a user half a minute and not their window.
            constexpr std::chrono::seconds kProfilerWait{30};
            const bool from_setting =
                profiling.decision().source == cube::profile::switch_source::setting;
            const std::chrono::seconds wait =
                from_setting ? cube::app::ProfilerSwitch::kWait : kProfilerWait;
            qInfo("Waiting up to %lld s for a profiler to connect (%s)",
                  static_cast<long long>(wait.count()),
                  from_setting ? "About > Developer, this start only"
                               : "--profile-wait, CUBEULATOR_PROFILE=wait");
            const bool connected = profiling.wait_for_profiler(wait);
            qInfo("%s",
                  connected ? "A profiler connected" : "No profiler connected: starting anyway");
        }
    }

    // Installed before anything else so a fault during startup is captured
    // too. What it installs, if anything, is the platform's own business
    // (interfaces/crash_handler.hpp).
    cube::platform::crash_handler::install();

    // The window's graphics API is fixed for the process's lifetime, so it is
    // chosen here, before any window exists, and the choice is guarded: a
    // launch that cannot use it falls back instead of failing to start
    // (cube/graphics/backend_choice.hpp, docs/graphics-api.md).
    const auto platform_info = cube::platform::platform_info::current();
    std::vector<std::string> available;
    for (const auto& backend : platform_info.graphics_backends) {
        available.push_back(backend.key);
    }
    // Not a chip in the Settings picker, but a backend the command line and
    // the chains can name wherever the platform says what it draws with.
    if (!platform_info.software_graphics_api.empty()) {
        available.emplace_back(cube::graphics::software);
    }
    cube::graphics::platform offered{
        .available = std::move(available),
        .automatic = platform_info.automatic_graphics_backends,
    };
    cube::app::graphics::Launch graphics(std::make_unique<QSettings>(), profile_arguments,
                                         std::move(offered), platform_info.software_graphics_api,
                                         cube::platform::graphics_probe::usable);

    QGuiApplication app(argc, argv);

    // Destroyed before the application (and its global thread pool) and after
    // the runtime that owns the workers: see ProfilerQuiesce.
    const ProfilerQuiesce profiling_quiesce(profiling);

    // The fonts compiled into the app (:/fonts) are registered before any QML
    // asks for a family. A build that has none is unaffected.
    cube::app::kit::installBundledFonts();

    introduceToProfiler();

    // The "startup" section brackets everything up to the first window: the
    // GUI can filter a capture to it, and it is where app.i18n_install and
    // app.load_qml spend their time.
    const std::uint32_t startup_section = CUBE_SECTION_ENTER("startup");

    // E4a - the process's identity (AppUserModelID, desktop file name, window
    // icon) and the remembered window geometry: what only the real application
    // does with its window. Declared before the runtime so that it outlives
    // the engine. The singletons DesktopShell.qml reads are the runtime's.
    cube::app::DesktopIntegration desktop(app);

    // The controllers (cube::app::AppControllers), their registration as QML
    // singletons and the engine that loads Main.qml are one AppRuntime, which
    // tests/system boots the same way.
    cube::app::AppRuntime runtime;
    desktop.prepare(runtime.engine());  // E4a: the window's initial geometry
    if (!runtime.load()) {
        return -1;
    }
    desktop.attach(runtime.engine());  // E4a: start remembering it
    SolveController& solveController = runtime.solve();
    QQmlApplicationEngine& engine = runtime.engine();

    CUBE_SECTION_LEAVE(startup_section);

    // The first presented frame is what proves the graphics API works; a
    // window that cannot be created with it restarts the application on the
    // next one (desktop/graphics_backend.hpp).
    QQuickWindow* const window = runtime.window();
    if (window != nullptr) {
        graphics.watch(*window);
    }

    // Tracy's "UI" frame set, the CPU and GPU zones around each Qt Quick
    // presentation and the frame-time plot all hang off RenderProfiler,
    // whose handlers run on the scene graph's render thread (direct
    // connections, not queued: the marks must timestamp the swap itself).
    // The unnamed frame set is the vision pass and "Capture" the camera -
    // three unrelated cadences, three sets.
    if (window != nullptr && cube::profiling::active()) {
        cube::app::RenderProfiler::install(*window);
    }

    // The Developer screen's switch can start the profiler in the middle of a
    // run. Threads that are already there keep no name in the trace, and the
    // start-up is not in it: that is what Wait for Tracy is for.
    cube::app::ProfilerSwitch& profiler = runtime.controllers().profiler;
    QObject::connect(&profiler, &cube::app::ProfilerSwitch::started, &app, [window]() {
        cube::app::installQsgLogBridge();
        announceProfiler(profilingSwitchName(cube::profile::switch_source::setting));
        introduceToProfiler();
        if (window != nullptr) {
            cube::app::RenderProfiler::install(*window);
        }
    });
    QObject::connect(&app, &QGuiApplication::applicationStateChanged, &profiler,
                     &cube::app::ProfilerSwitch::setApplicationState);

    // CUBE_SOLVE_DEMO=<number>: open on the solve screen with a cube
    // scrambled from that seed, no camera and no scan. For working on the
    // solve screen itself - trying how a move is shown does not need a real
    // cube read first. CUBE_SOLVE_DEMO_MOVE=<n> opens it n moves in, and
    // CUBE_SOLVE_DEMO_SIZE=<n> makes it a cube of that side length, 2 to 9
    // (3 unless said): the way to see a bigger cube without one in hand.
    bool demo = false;
    const unsigned demo_seed = qEnvironmentVariable("CUBE_SOLVE_DEMO").toUInt(&demo);
    if (demo) {
        const int moves_in = qEnvironmentVariable("CUBE_SOLVE_DEMO_MOVE").toInt();
        const int demo_size = std::clamp(qEnvironmentVariable("CUBE_SOLVE_DEMO_SIZE", "3").toInt(),
                                         cube::nxn::kMinSize, cube::nxn::kMaxSize);
        if (demo_size == 3) {
            solveController.solveCube(cube::solver::random_scramble(demo_seed));
        } else {
            solveController.solveCube(cube::nxn::random_scramble(
                {.size = demo_size, .seed = demo_seed, .moves = 40 + (8 * demo_size)}));
        }
        QObject* app_state = engine.singletonInstance<QObject*>("Cubeulator", "AppState");
        app_state->setProperty("solveCamera", false);
        auto show_when_solved = std::make_shared<QMetaObject::Connection>();
        *show_when_solved = QObject::connect(
            &solveController, &SolveController::stateChanged, app_state,
            [&solveController, app_state, show_when_solved, moves_in]() {
                if (solveController.isSolving()) {
                    return;
                }
                QObject::disconnect(*show_when_solved);
                QStringList solution;
                for (const QVariant& move : solveController.moves()) {
                    solution.append(move.toMap().value(QStringLiteral("notation")).toString());
                }
                qInfo("CUBE_SOLVE_DEMO: %s", qPrintable(solution.join(QLatin1Char(' '))));
                for (int i = 0; i < moves_in; ++i) {
                    solveController.nextMove();
                }
                app_state->setProperty("screen", QStringLiteral("solve"));
            });
    }

    // CUBE_REVIEW_DEMO=<number>: open on the screen where a misread scan is put
    // right, with a cube scrambled from that seed that the "camera" has misread (two
    // stickers swapped and marked as doubtful, and one more mark). For working on
    // that screen without scanning a cube badly on purpose. CUBE_REVIEW_DEMO_SIZE=<n>
    // makes it a cube of that side length, 2 to 9 (3 unless said);
    // CUBE_REVIEW_DEMO_TURNED=1 has the camera say it could not tell which way up
    // each side was held. The answer is printed.
    bool review = false;
    const unsigned review_seed = qEnvironmentVariable("CUBE_REVIEW_DEMO").toUInt(&review);
    if (review) {
        const int review_size =
            std::clamp(qEnvironmentVariable("CUBE_REVIEW_DEMO_SIZE", "3").toInt(),
                       cube::nxn::kMinSize, cube::nxn::kMaxSize);
        const bool turned = qEnvironmentVariable("CUBE_REVIEW_DEMO_TURNED") == QLatin1String("1");
        runtime.controllers().colours.loadReading(
            cube::app::demo_reading(review_seed, review_size, !turned));
        for (const auto& sticker : cube::app::demo_misread_stickers(review_seed, review_size)) {
            qInfo("CUBE_REVIEW_DEMO: side %c sticker %d should be colour %d", sticker.side,
                  sticker.index + 1, static_cast<int>(sticker.colour));
        }
        QObject* app_state = engine.singletonInstance<QObject*>("Cubeulator", "AppState");
        app_state->setProperty("solveCamera", false);
        app_state->setProperty("coloursFromScan", true);
        app_state->setProperty("screen", QStringLiteral("colours"));
    }

    return QGuiApplication::exec();
}
