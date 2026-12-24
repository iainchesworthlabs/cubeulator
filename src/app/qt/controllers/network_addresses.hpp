// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once

#include <QHostAddress>
#include <QList>
#include <QStringList>

namespace cube::app {

// A network interface as reachable_addresses() needs it: what the system says
// of it, and its addresses. Not Qt's QNetworkInterface, which its browser kit
// does not have.
struct NetworkInterface {
    bool up = false;
    bool running = false;
    bool loopback = false;
    bool point_to_point = false;
    QList<QHostAddress> addresses;
};

// The addresses at which a computer on the same network may reach this device:
// those of the interfaces that are running, less the loopback one, the
// point-to-point ones (a phone's mobile data, a VPN) and the addresses that
// hold on one link only. IPv4 alone where there is any, because it is the one
// people type, and IPv6 otherwise.
[[nodiscard]] QStringList reachable_addresses(const QList<NetworkInterface>& interfaces);

// reachable_addresses() of this device, as they are now. One definition for each
// kind of platform: device_addresses.cpp asks Qt, and device_addresses_none.cpp
// is for where Qt has no network interfaces (CUBEULATOR_PLATFORM_NETWORK_INTERFACES).
[[nodiscard]] QStringList device_addresses();

}  // namespace cube::app
