// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
// This device's addresses, from Qt's list of its network interfaces.
#include "controllers/network_addresses.hpp"

#include <QNetworkAddressEntry>
#include <QNetworkInterface>

namespace cube::app {

QStringList device_addresses() {
    QList<NetworkInterface> found;
    for (const QNetworkInterface& link : QNetworkInterface::allInterfaces()) {
        const QNetworkInterface::InterfaceFlags flags = link.flags();
        NetworkInterface seen{.up = flags.testFlag(QNetworkInterface::IsUp),
                              .running = flags.testFlag(QNetworkInterface::IsRunning),
                              .loopback = flags.testFlag(QNetworkInterface::IsLoopBack),
                              .point_to_point = flags.testFlag(QNetworkInterface::IsPointToPoint),
                              .addresses = {}};
        for (const QNetworkAddressEntry& entry : link.addressEntries()) {
            seen.addresses.push_back(entry.ip());
        }
        found.push_back(seen);
    }
    return reachable_addresses(found);
}

}  // namespace cube::app
