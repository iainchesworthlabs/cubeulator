// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
#include "ScreenReader.hpp"

#include "interfaces/accessibility.hpp"

#include <QAccessible>
#include <QCoreApplication>
#include <QKeyEvent>

namespace {

// Every item below `iface` that the accessibility tree lists, leaving out `keep`
// and what is in it.
void collect(QAccessibleInterface* iface, const QObject* keep, QList<QObject*>& out) {
    for (int i = 0; i < iface->childCount(); ++i) {
        QAccessibleInterface* child = iface->child(i);
        if (child == nullptr || child->object() == keep) {
            continue;
        }
        collect(child, keep, out);
        if (child->object() != nullptr) {
            out.append(child->object());
        }
    }
}

// The object behind an item's `Accessible.` properties, which the item owns, or
// nullptr. It is set directly and not through the QML property of that name:
// a list's row can be on its way out when a dialog closes, with its QML context
// already gone, and resolving the property against that crashes.
[[nodiscard]] QObject* accessible_of(const QObject* item) {
    for (QObject* child : item->children()) {
        if (child->inherits("QQuickAccessibleAttached")) {
            return child;
        }
    }
    return nullptr;
}

}  // namespace

ScreenReader::ScreenReader(QObject* parent) : QObject(parent) {}

void ScreenReader::install(QQuickWindow* window) {
    window_ = window;
    // The gestures outlive this object where the engine is made again (the
    // tests do), so they hold it weakly.
    const QPointer<ScreenReader> self(this);
    cube::platform::accessibility::install({
        .back = [self]() { return self && self->back(); },
        .primary = [self]() { return self && self->primaryAction(); },
    });
}

void ScreenReader::hideBehind(QQuickItem* modal) {
    if (modal == nullptr || modal->parentItem() == nullptr || hidden_.contains(modal)) {
        return;
    }
    QAccessibleInterface* under = QAccessible::queryAccessibleInterface(modal->parentItem());
    // The window's own content item, where a sheet that covers the whole window is
    // put, has no interface of its own: the window's lists the same things.
    if (under == nullptr && modal->window() != nullptr) {
        under = QAccessible::queryAccessibleInterface(modal->window());
    }
    if (under == nullptr) {
        return;
    }
    // All of them are found before any is hidden: hiding one moves its children
    // up the tree.
    QList<QObject*> found;
    collect(under, modal, found);
    QList<QPointer<QObject>>& hidden = hidden_[modal];
    for (const QObject* item : found) {
        if (QObject* accessible = accessible_of(item); accessible != nullptr) {
            // Only what is listed was collected, so listed is what it goes back to.
            accessible->setProperty("ignored", true);
            hidden.append(accessible);
        }
    }
    connect(modal, &QObject::destroyed, this, [this](QObject* gone) { hidden_.remove(gone); });
}

void ScreenReader::showBehind(QQuickItem* modal) {
    const QList<QPointer<QObject>> hidden = hidden_.take(modal);
    for (const QPointer<QObject>& accessible : hidden) {
        if (accessible) {
            accessible->setProperty("ignored", false);
        }
    }
    if (modal != nullptr) {
        disconnect(modal, &QObject::destroyed, this, nullptr);
    }
}

bool ScreenReader::back() {
    return press(Qt::Key_Escape);
}

bool ScreenReader::primaryAction() {
    return press(Qt::Key_Space);
}

bool ScreenReader::press(Qt::Key key) {
    if (!window_) {
        return false;
    }
    QKeyEvent down(QEvent::KeyPress, key, Qt::NoModifier);
    QCoreApplication::sendEvent(window_, &down);
    const bool answered = down.isAccepted();
    // The key may have changed the screen, or closed the window.
    if (window_) {
        QKeyEvent up(QEvent::KeyRelease, key, Qt::NoModifier);
        QCoreApplication::sendEvent(window_, &up);
    }
    return answered;
}
