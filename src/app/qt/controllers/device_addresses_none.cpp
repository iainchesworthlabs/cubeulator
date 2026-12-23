// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
// No addresses: for a platform whose Qt cannot list its network interfaces (the
// browser), which has no profiler to connect to either. Compiled where the
// platform's fragment sets CUBEULATOR_PLATFORM_NETWORK_INTERFACES to OFF.
#include "controllers/network_addresses.hpp"

namespace cube::app {

QStringList device_addresses() {
    return {};
}

}  // namespace cube::app
