// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
#include "app_runtime.hpp"

#include "i18n/language_manager.hpp"

#include <cube/profiling.hpp>

#include <QCoreApplication>
#include <QGuiApplication>
#include <QLocale>
#include <QQuickWindow>

#include <utility>

namespace cube::app {

AppRuntime::AppRuntime() {
    wire();
}

AppRuntime::AppRuntime(std::filesystem::path diagnostics_dir)
    : controllers_(std::move(diagnostics_dir)) {
    wire();
}

void AppRuntime::wire() {
    controllers_.registerWithQml();
    desktop_.registerWithQml();
    controllers_.addImageProviders(engine_);
    // The language - translators, direction, locale - before the first frame.
    // A GUI application exists by now: the controllers' timers and the engine
    // need one as well.
    CUBE_ZONE_SCOPED_N("app.i18n_install");
    cube::i18n::LanguageManager* languages =
        cube::i18n::install(*qobject_cast<QGuiApplication*>(QCoreApplication::instance()), engine_);
    // Read aloud speaks the app's language, which is the default locale once the
    // manager has switched to it.
    QObject::connect(languages, &cube::i18n::LanguageManager::currentLanguageChanged,
                     &controllers_.readAloud,
                     [this]() { controllers_.readAloud.setLanguage(QLocale()); });
    controllers_.readAloud.setLanguage(QLocale());
}

bool AppRuntime::load() {
    // Startup's largest single cost: the QML module compiles/instantiates here.
    CUBE_ZONE_SCOPED_N("app.load_qml");
    engine_.loadFromModule("Cubeulator", "Main");
    return !engine_.rootObjects().isEmpty();
}

QQuickWindow* AppRuntime::window() const {
    const auto roots = engine_.rootObjects();
    return roots.isEmpty() ? nullptr : qobject_cast<QQuickWindow*>(roots.first());
}

}  // namespace cube::app
