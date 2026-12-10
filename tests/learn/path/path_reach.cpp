// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
// The path and the lesson: the screens and states the reach gate wants seen
// (reach.hpp).

#include "reach.hpp"

namespace {

using cube::systest::App;

const cube::systest::MoreReach kPath{
    {{"learn", "LearnScreen.qml", ""},
     {"lesson", "LessonScreen.qml", "no control leads here until the path lists its lessons"}},
    {{"learn", "path", [](App& a) { return a.screen() == "learn"; }, ""},
     {"lesson", "shown", [](App& a) { return a.screen() == "lesson"; }, ""}},
};

}  // namespace
