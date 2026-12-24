// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
#include "controllers/network_addresses.hpp"

#include <QAbstractSocket>

namespace cube::app {

QStringList reachable_addresses(const QList<NetworkInterface>& interfaces) {
    QStringList version_4;
    QStringList version_6;
    for (const NetworkInterface& link : interfaces) {
        if (!link.up || !link.running || link.loopback || link.point_to_point) {
            continue;
        }
        for (const QHostAddress& address : link.addresses) {
            if (!address.isLoopback() && !address.isLinkLocal()) {
                const bool is_4 = address.protocol() == QAbstractSocket::IPv4Protocol;
                (is_4 ? version_4 : version_6).push_back(address.toString());
            }
        }
    }
    return version_4.isEmpty() ? version_6 : version_4;
}

}  // namespace cube::app
