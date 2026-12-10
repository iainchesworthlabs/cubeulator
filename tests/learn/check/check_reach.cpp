// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
// Check my cube: the screens and states the reach gate wants seen (reach.hpp).
// It is a panel over the lesson, so its states are the lesson screen's.

#include "reach.hpp"

#include "app_runtime.hpp"
#include "learn/check/lesson_check.hpp"

namespace {

using cube::app::LessonCheck;
using cube::systest::App;

[[nodiscard]] bool check_is(App& a, LessonCheck::Answer answer) {
    return a.screen() == "lesson" && a.app_state().property("lessonPanel").toString() == "check" &&
           a.runtime().controllers().lessonCheck.answer() == answer;
}

const cube::systest::MoreReach kCheck{
    {},
    {
        {"lesson", "check-looking", [](App& a) { return check_is(a, LessonCheck::Looking); }, ""},
        {"lesson", "check-done", [](App& a) { return check_is(a, LessonCheck::Done); }, ""},
        {"lesson", "check-nearly", [](App& a) { return check_is(a, LessonCheck::Nearly); }, ""},
        {"lesson", "check-earlier-broke",
         [](App& a) { return check_is(a, LessonCheck::EarlierBroke); }, ""},
        {"lesson", "check-unseen", [](App& a) { return check_is(a, LessonCheck::Unseen); }, ""},
    },
};

}  // namespace
