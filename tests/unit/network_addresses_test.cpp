// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
// Which of a device's addresses the Developer screen gives to somebody who
// wants to connect a profiler to it over the network (docs/profiling.md).
#include <catch2/catch_test_macros.hpp>

#include "controllers/network_addresses.hpp"

#include <QHostAddress>
#include <QNetworkInterface>
#include <QStringList>

using cube::app::NetworkInterface;
using cube::app::reachable_addresses;

namespace {

constexpr auto kRuns = QNetworkInterface::IsUp | QNetworkInterface::IsRunning;

QHostAddress at(const char* address) {
    return QHostAddress(QString::fromLatin1(address));
}

}  // namespace

TEST_CASE("a phone's address is that of its Wi-Fi, not of mobile data or a VPN", "[network]") {
    const NetworkInterface loopback{.flags = kRuns | QNetworkInterface::IsLoopBack,
                                    .addresses = {at("127.0.0.1")}};
    const NetworkInterface mobile{.flags = kRuns | QNetworkInterface::IsPointToPoint,
                                  .addresses = {at("10.20.30.40")}};
    const NetworkInterface wifi{.flags = kRuns | QNetworkInterface::CanBroadcast,
                                .addresses = {at("fe80::1"), at("2001:db8::5"), at("192.0.2.78")}};
    CHECK(reachable_addresses({loopback, mobile, wifi}) == QStringList{"192.0.2.78"});
}

TEST_CASE("every network that a computer may be on is listed", "[network]") {
    const NetworkInterface cable{.flags = kRuns, .addresses = {at("192.0.2.87")}};
    const NetworkInterface wifi{.flags = kRuns, .addresses = {at("198.51.100.4")}};
    CHECK(reachable_addresses({cable, wifi}) == QStringList{"192.0.2.87", "198.51.100.4"});
}

TEST_CASE("an interface that is down, or has only a link's own address, is not listed",
          "[network]") {
    const NetworkInterface down{.flags = {}, .addresses = {at("192.0.2.5")}};
    const NetworkInterface unplugged{.flags = QNetworkInterface::IsUp,
                                     .addresses = {at("192.0.2.6")}};
    const NetworkInterface alone{.flags = kRuns, .addresses = {at("169.254.10.20"), at("fe80::2")}};
    CHECK(reachable_addresses({down, unplugged, alone}).isEmpty());
    CHECK(reachable_addresses({}).isEmpty());
}

TEST_CASE("an IPv6 address is listed where there is no IPv4 one", "[network]") {
    const NetworkInterface wifi{.flags = kRuns, .addresses = {at("fe80::1"), at("2001:db8::5")}};
    CHECK(reachable_addresses({wifi}) == QStringList{"2001:db8::5"});
}

TEST_CASE("this device's own addresses are ones that a computer can type", "[network]") {
    for (const QString& text : cube::app::device_addresses()) {
        INFO(text.toStdString());
        const QHostAddress address(text);
        CHECK_FALSE(address.isNull());
        CHECK_FALSE(address.isLoopback());
    }
}
