// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
// Help in layers: the screens and states the reach gate wants seen (reach.hpp).
// help_system_test.cpp visits them. (A cube that makes no sense is not here: no
// scan hands one over.)

#include "reach.hpp"

#include "app_runtime.hpp"
#include "learn/help/lesson_help.hpp"

namespace {

using cube::app::LessonHelp;
using cube::systest::App;

[[nodiscard]] bool helping(App& a, LessonHelp::Stage stage) {
    return a.screen() == "lesson" && a.app_state().property("lessonPanel").toString() == "help" &&
           a.runtime().controllers().lessonHelp.stage() == stage;
}

[[nodiscard]] bool on_screen(App& a) {
    return a.runtime().controllers().lessonHelp.onScreen();
}

const cube::systest::MoreReach kHelp{
    {},
    {{"lesson", "help-need-cube", [](App& a) { return helping(a, LessonHelp::NeedCube); }, ""},
     {"lesson", "help-scanning", [](App& a) { return helping(a, LessonHelp::Scanning); }, ""},
     {"lesson", "help-camera-unavailable",
      [](App& a) {
          return helping(a, LessonHelp::Scanning) &&
                 !a.runtime().directScan().cameraError().isEmpty();
      },
      ""},
     {"lesson", "help-colours-alike", [](App& a) { return helping(a, LessonHelp::ColoursAlike); },
      ""},
     {"lesson", "help-not-ready", [](App& a) { return helping(a, LessonHelp::NotReady); }, ""},
     {"lesson", "help-which-piece", [](App& a) { return helping(a, LessonHelp::WhichPiece); }, ""},
     {"lesson", "help-idea", [](App& a) { return helping(a, LessonHelp::Idea); }, ""},
     {"lesson", "help-show-me-own-cube",
      [](App& a) { return helping(a, LessonHelp::ShowMe) && !on_screen(a); }, ""},
     {"lesson", "help-show-me-on-screen",
      [](App& a) { return helping(a, LessonHelp::ShowMe) && on_screen(a); }, ""},
     {"lesson", "help-done", [](App& a) { return helping(a, LessonHelp::Done); }, ""}},
};

}  // namespace
