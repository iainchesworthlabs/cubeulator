// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once

// A 2x2 that six sides square to the camera leave open between two real cubes, for tests
// of what the lessons make of a scan that cannot say which cube it saw.

#include <cube/nxn/cube.hpp>
#include <cube/nxn/notation.hpp>

namespace cube::test {

// A solved 2x2 with its top corners moved about, so that the white side is still made.
// Its six sides all look different, and fit two cubes, both with the white side made.
[[nodiscard]] inline nxn::NCube two_by_two_done_two_ways() {
    nxn::NCube cube = nxn::NCube::solved(2).value();
    cube.apply(nxn::layers_of(nxn::parse("U R U R' U R U2 R' U R U' L' U R' U' L", 2).value()));
    return cube;
}

}  // namespace cube::test
