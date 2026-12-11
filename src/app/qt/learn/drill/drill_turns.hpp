// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once

#include <cube/nxn/cube.hpp>
#include <cube/solver/cube.hpp>

#include <cstddef>
#include <optional>
#include <vector>

namespace cube::app {

// A few turns to be made one at a time, and how far the learner has got with
// them: on their own cube, where all there is to go on is that they say (or the
// camera sees) the turn is made; or on the cube on screen, where every turn
// they make is known, the one asked for or not.
//
// A turn not asked for has to be undone before anything else, and undoing it
// takes it away again: nothing is left behind to confuse.
class DrillTurns {
public:
    // `turns` to be made from `start`, in the cube's own frame.
    void begin(const cube::nxn::NCube& start, std::vector<cube::solver::Move> turns);
    void clear();

    // The cube as it stands now. Empty before begin().
    [[nodiscard]] std::optional<cube::nxn::NCube> cube() const;
    // The turn to make now: the next one, or what is left of a half turn half
    // made, or the way back from a turn that was not asked for. Empty once all
    // are made.
    [[nodiscard]] std::optional<cube::solver::Move> asked() const;
    // Every turn made, and nothing extra to undo.
    [[nodiscard]] bool finished() const noexcept;

    [[nodiscard]] const std::optional<cube::nxn::NCube>& start() const noexcept { return start_; }
    [[nodiscard]] const std::vector<cube::solver::Move>& turns() const noexcept { return turns_; }
    // How many of the turns are made.
    [[nodiscard]] std::size_t made() const noexcept { return index_; }
    [[nodiscard]] bool offTrack() const noexcept { return !strayed_.empty(); }
    // One quarter of a half turn is made.
    [[nodiscard]] bool halfDone() const noexcept { return strayed_.empty() && partial_ != 0; }
    [[nodiscard]] bool canGoBack() const noexcept {
        return !strayed_.empty() || partial_ != 0 || index_ > 0;
    }

    // The asked-for turn is taken as made: the learner pressed Next, or the
    // camera saw it.
    void next();
    // A turn made on the cube on screen, asked for or not.
    void turned(const cube::solver::Move& move);
    // One step back. False when there is nothing to go back over.
    bool back();

private:
    void stray(const cube::solver::Move& move);

    std::optional<cube::nxn::NCube> start_;
    std::vector<cube::solver::Move> turns_;
    std::size_t index_ = 0;
    // Quarters made of the turn asked for, and turns made that were not asked
    // for, oldest first.
    int partial_ = 0;
    std::vector<cube::solver::Move> strayed_;
};

}  // namespace cube::app
