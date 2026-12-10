// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
// Who's learning?: the screens and states the reach gate wants seen (reach.hpp).

#include "reach.hpp"

namespace {

using cube::systest::App;

const cube::systest::MoreReach kCards{
    {{"learners", "LearnersScreen.qml",
      "no control leads here until the cards are made: AppState.openLearn() goes to the path"}},
    {{"learners", "cards", [](App& a) { return a.screen() == "learners"; }, ""}},
};

}  // namespace
