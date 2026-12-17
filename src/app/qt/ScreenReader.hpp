// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once

#include <qqmlintegration.h>
#include <QHash>
#include <QList>
#include <QObject>
#include <QPointer>
#include <QQuickItem>
#include <QQuickWindow>

// What a screen reader needs that QML's Accessible properties cannot say.
//
// A dialog drawn over a screen covers it to the eye and to a finger, but not to a
// screen reader: everything underneath is still in the accessibility tree, so
// VoiceOver can be swiped to it and can press it. hideBehind() takes what is
// under a dialog out of the tree, and showBehind() puts it back.
//
// And VoiceOver's gestures, which Qt does not pass on: the two-finger scrub is
// Esc, which every screen with a way back already answers, and the two-finger
// double tap is Space, the next turn on the solve screen and play or pause on
// the solution.
class ScreenReader : public QObject {
    Q_OBJECT
    QML_ELEMENT
    QML_SINGLETON

public:
    explicit ScreenReader(QObject* parent = nullptr);

    // Connects the platform's gestures to the keys of `window`.
    Q_INVOKABLE void install(QQuickWindow* window);

    // Takes everything under `modal`'s parent, except `modal` itself, out of the
    // accessibility tree, until showBehind(modal). A `modal` put in the window's
    // content item (a sheet over the whole window) takes everything in the window.
    Q_INVOKABLE void hideBehind(QQuickItem* modal);
    Q_INVOKABLE void showBehind(QQuickItem* modal);

    // What the gestures do; each is whether anything answered the key.
    Q_INVOKABLE bool back();
    Q_INVOKABLE bool primaryAction();

private:
    bool press(Qt::Key key);

    QPointer<QQuickWindow> window_;
    QHash<QObject*, QList<QPointer<QObject>>> hidden_;
};
