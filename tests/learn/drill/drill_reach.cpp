// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
// Practise this, and coming back: the screens and states the reach gate wants seen (reach.hpp).
// drill_system_test.cpp visits them.

#include "reach.hpp"

#include "app_runtime.hpp"
#include "learn/drill/lesson_drill.hpp"

#include <QString>

namespace {

using cube::app::LessonDrill;
using cube::systest::App;

[[nodiscard]] bool panel_at(App& a, const char* panel, LessonDrill::Stage stage) {
    return a.screen() == "lesson" &&
           a.app_state().property("lessonPanel").toString() == QString::fromLatin1(panel) &&
           a.runtime().controllers().lessonDrill.stage() == stage;
}

[[nodiscard]] bool on_screen(App& a) {
    return a.runtime().controllers().lessonDrill.onScreen();
}

const cube::systest::MoreReach kDrill{
    {},
    {{"lesson", "drill-choose", [](App& a) { return panel_at(a, "drill", LessonDrill::Choose); },
      ""},
     {"lesson", "drill-solved-cube-first",
      [](App& a) { return panel_at(a, "drill", LessonDrill::GetReady); }, ""},
     {"lesson", "drill-turns-on-screen",
      [](App& a) { return panel_at(a, "drill", LessonDrill::Turns) && on_screen(a); }, ""},
     {"lesson", "drill-turns-own-cube",
      [](App& a) { return panel_at(a, "drill", LessonDrill::Turns) && !on_screen(a); }, ""},
     {"lesson", "drill-try-on-screen",
      [](App& a) { return panel_at(a, "drill", LessonDrill::Try) && on_screen(a); }, ""},
     {"lesson", "drill-try-own-cube",
      [](App& a) { return panel_at(a, "drill", LessonDrill::Try) && !on_screen(a); }, ""},
     {"lesson", "drill-solved", [](App& a) { return panel_at(a, "drill", LessonDrill::Solved); },
      ""},
     {"lesson", "drill-scanning",
      [](App& a) { return panel_at(a, "drill", LessonDrill::Scanning); }, ""},
     {"lesson", "come-back-offer",
      [](App& a) { return panel_at(a, "comeBack", LessonDrill::Offer); }, ""},
     {"lesson", "come-back-warm-up",
      [](App& a) { return panel_at(a, "comeBack", LessonDrill::WarmUp); }, ""},
     {"lesson", "come-back-scanning",
      [](App& a) { return panel_at(a, "comeBack", LessonDrill::Scanning); }, ""},
     {"lesson", "come-back-turns",
      [](App& a) { return panel_at(a, "comeBack", LessonDrill::Turns); }, ""},
     {"lesson", "come-back-ready",
      [](App& a) { return panel_at(a, "comeBack", LessonDrill::Ready); }, ""}},
};

}  // namespace
