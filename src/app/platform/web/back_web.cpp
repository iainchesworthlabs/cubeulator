// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
#include "platform/web/app_lookup_web.hpp"

#include <emscripten.h>

#include <QCoreApplication>
#include <QEvent>
#include <QKeyEvent>
#include <QObject>
#include <QQuickItem>
#include <QQuickWindow>
#include <QString>
#include <QVariant>

// The browser's Back button goes back a screen in the app, as a phone's does.
//
// The page (back_web.js) keeps an entry of its own on the browser's history and
// calls cube_web_back() when Back takes it off. What happens then is what
// happens for Android's back: the Back key, which every screen and panel already
// answers to, so there is one way back to keep right and not two.
//
// This file is compiled straight into the application target (see
// platform.cmake, cube_platform_deploy_qt_runtime), not into the platform
// library: nothing in the app refers to it, and an object file in a static
// library that nothing refers to is not linked.

// Provided by back_web.js.
extern "C" {
void cube_web_back_install();
}

namespace {

// Registers the page's listeners when the module starts, from the main thread,
// before main().
struct Installer {
    Installer() { cube_web_back_install(); }
};
const Installer installer;

}  // namespace

extern "C" {

// Called by the page, on the main thread - which is the Qt thread here. 1 if the
// app went back a screen; 0 on Home, or before there is an app, where there is
// nowhere to go back to.
EMSCRIPTEN_KEEPALIVE int cube_web_back() {
    using cube::platform::web::engine_of;
    using cube::platform::web::main_window;
    using cube::platform::web::singleton;

    QQuickWindow* window = main_window();
    if (window == nullptr) {
        return 0;
    }
    const QObject* state = singleton(engine_of(window), QStringLiteral("AppState"));
    if (state == nullptr || state->property("screen").toString() == QStringLiteral("launch")) {
        return 0;
    }
    // A page that has given the keyboard up to the browser's own buttons has
    // nothing for the key to go to.
    if (window->activeFocusItem() == nullptr) {
        window->contentItem()->setFocus(true);
    }
    QKeyEvent press(QEvent::KeyPress, Qt::Key_Back, Qt::NoModifier);
    QCoreApplication::sendEvent(window, &press);
    QKeyEvent release(QEvent::KeyRelease, Qt::Key_Back, Qt::NoModifier);
    QCoreApplication::sendEvent(window, &release);
    return 1;
}

}  // extern "C"
