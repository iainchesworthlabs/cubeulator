// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
#include "learn/drill/drill_turns.hpp"

#include <utility>

namespace cube::app {

using cube::nxn::NCube;
using cube::solver::Move;

void DrillTurns::begin(const NCube& start, std::vector<Move> turns) {
    clear();
    start_ = start;
    turns_ = std::move(turns);
}

void DrillTurns::clear() {
    start_.reset();
    turns_.clear();
    index_ = 0;
    partial_ = 0;
    strayed_.clear();
}

std::optional<NCube> DrillTurns::cube() const {
    if (!start_) {
        return std::nullopt;
    }
    NCube cube = *start_;
    for (std::size_t i = 0; i < index_; ++i) {
        cube.apply(turns_.at(i));
    }
    if (partial_ != 0 && index_ < turns_.size()) {
        cube.apply(Move{.face = turns_.at(index_).face, .turns = partial_});
    }
    for (const Move& move : strayed_) {
        cube.apply(move);
    }
    return cube;
}

std::optional<Move> DrillTurns::asked() const {
    if (!strayed_.empty()) {
        return Move{.face = strayed_.back().face, .turns = 4 - strayed_.back().turns};
    }
    if (index_ >= turns_.size()) {
        return std::nullopt;
    }
    const Move wanted = turns_.at(index_);
    return Move{.face = wanted.face, .turns = (wanted.turns - partial_ + 4) % 4};
}

bool DrillTurns::finished() const noexcept {
    return start_.has_value() && strayed_.empty() && index_ >= turns_.size();
}

void DrillTurns::next() {
    if (const std::optional<Move> move = asked()) {
        turned(*move);
    }
}

void DrillTurns::stray(const Move& move) {
    if (!strayed_.empty() && strayed_.back().face == move.face) {
        const int together = (strayed_.back().turns + move.turns) % 4;
        if (together == 0) {
            strayed_.pop_back();
        } else {
            strayed_.back().turns = together;
        }
        return;
    }
    strayed_.push_back(move);
}

void DrillTurns::turned(const Move& move) {
    if (!start_ || finished() || move.turns < 1 || move.turns > 3) {
        return;
    }
    if (!strayed_.empty() || move.face != turns_.at(index_).face) {
        stray(move);
        return;
    }
    const Move wanted = turns_.at(index_);
    partial_ = (partial_ + move.turns) % 4;
    if (partial_ == wanted.turns) {
        partial_ = 0;
        ++index_;
    } else if (partial_ != 0 && wanted.turns != 2) {
        // The side asked for, turned the wrong way. (Half a half turn is on the
        // way, whichever way round it was.)
        stray({.face = move.face, .turns = std::exchange(partial_, 0)});
    }
}

bool DrillTurns::back() {
    if (!strayed_.empty()) {
        strayed_.clear();
    } else if (partial_ != 0) {
        partial_ = 0;
    } else if (index_ > 0) {
        --index_;
    } else {
        return false;
    }
    return true;
}

}  // namespace cube::app
