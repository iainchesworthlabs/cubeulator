// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
// Who wants to learn? and the path's menu: the screens and states the reach gate
// wants seen (reach.hpp).

#include "reach.hpp"

#include <QQuickItem>

namespace {

using cube::systest::App;

// Who wants to learn? showing this (LearnersScreen.view).
[[nodiscard]] bool learners_showing(App& a, const char* view) {
    return a.screen() == "learners" && a.screen_item() != nullptr &&
           a.screen_item()->property("view").toString() == view;
}

// Something of this name is on show.
[[nodiscard]] bool on_show(App& a, const char* object_name) {
    for (const QQuickItem* item : a.find_all(object_name)) {
        if (item->isVisible()) {
            return true;
        }
    }
    return false;
}

const cube::systest::MoreReach kCards{
    {{"learners", "LearnersScreen.qml", ""}},
    {
        {"learners", "cards", [](App& a) { return learners_showing(a, "cards"); }, ""},
        {"learners", "one-card", [](App& a) { return learners_showing(a, "one"); }, ""},
        {"learners", "welcome-back", [](App& a) { return learners_showing(a, "welcome"); }, ""},
        {"learners", "picking-a-picture", [](App& a) { return learners_showing(a, "choosing"); },
         ""},
        {"learners", "asking-to-remove", [](App& a) { return on_show(a, "learners.removeDialog"); },
         ""},
        {"learners", "asking-to-start-fresh",
         [](App& a) { return on_show(a, "learners.freshDialog"); }, ""},
        {"learn", "asking-for-a-picture", [](App& a) { return on_show(a, "learn.pickPicture"); },
         ""},
        {"learn", "menu-open", [](App& a) { return on_show(a, "learn.menuSheet"); }, ""},
        {"learn", "asking-to-start-again",
         [](App& a) { return on_show(a, "learn.startAgainDialog"); }, ""},
    },
};

}  // namespace
