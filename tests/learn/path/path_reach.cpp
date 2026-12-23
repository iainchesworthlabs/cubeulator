// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
// The path and the lesson: the screens and states the reach gate wants seen
// (reach.hpp). path_system_test.cpp visits them.

#include "reach.hpp"

#include "app_runtime.hpp"

namespace {

using cube::systest::App;

[[nodiscard]] bool on_lesson_with_panel(App& a, bool up) {
    return a.screen() == "lesson" &&
           a.app_state().property("lessonPanel").toString().isEmpty() != up;
}

[[nodiscard]] bool celebrating(App& a) {
    auto& learn = a.runtime().controllers().learn;
    return on_lesson_with_panel(a, false) &&
           learn.celebrating() == static_cast<int>(learn.lesson());
}

const cube::systest::MoreReach kPath{
    {{"learn", "LearnScreen.qml", ""}, {"lesson", "LessonScreen.qml", ""}},
    {{"learn", "path",
      [](App& a) { return a.screen() == "learn" && !a.runtime().controllers().learn.courseDone(); },
      ""},
     {"learn", "course-done",
      [](App& a) { return a.screen() == "learn" && a.runtime().controllers().learn.courseDone(); },
      ""},
     {"lesson", "shown", [](App& a) { return on_lesson_with_panel(a, false); }, ""},
     {"lesson", "panel-up", [](App& a) { return on_lesson_with_panel(a, true); }, ""},
     {"lesson", "words",
      [](App& a) { return a.screen() == "lesson" && a.find("words.sheet") != nullptr; }, ""},
     {"lesson", "celebrating",
      [](App& a) { return celebrating(a) && !a.runtime().controllers().learn.courseDone(); }, ""},
     {"lesson", "course-celebrating",
      [](App& a) { return celebrating(a) && a.runtime().controllers().learn.courseDone(); }, ""}},
};

}  // namespace
