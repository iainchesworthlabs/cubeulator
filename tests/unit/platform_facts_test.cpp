// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
#include <catch2/catch_test_macros.hpp>

#include "controllers/platform_facts.hpp"
#include "interfaces/platform_info.hpp"

#include <QString>
#include <QStringList>

// What the platform says about itself, as QML reads it. The interface text is
// set in a named family for Japanese and Chinese (Theme.qml), so every
// platform has to name at least one, and a name has to be a name: a blank in
// the list would be matched against the installed families as "".
TEST_CASE("The platform names families for Japanese and Chinese", "[platform]") {
    const cube::app::PlatformFacts facts;

    for (const QStringList& faces : {facts.japaneseFaces(), facts.chineseFaces()}) {
        REQUIRE_FALSE(faces.isEmpty());
        for (const QString& face : faces) {
            INFO("face: '" << face.toStdString() << "'");
            REQUIRE_FALSE(face.trimmed().isEmpty());
        }
    }
}

TEST_CASE("The platform offers at least one graphics backend", "[platform]") {
    const cube::app::PlatformFacts facts;
    REQUIRE_FALSE(facts.graphicsBackends().isEmpty());
}

// These tests are built for the desktops only, where teaching mode behaves as on
// a family's device and keeps its records in a file.
TEST_CASE("A computer is a family's device, and its files are there next time", "[platform]") {
    const auto info = cube::platform::platform_info::current();
    CHECK(info.device_kind == cube::platform::platform_info::DeviceKind::family);
    CHECK(info.files_survive_restart);
}

// A fault report names it (AboutInfo::faultReport); every computer has a camera
// to read.
TEST_CASE("A computer says what its camera is read through", "[platform]") {
    CHECK_FALSE(cube::platform::platform_info::current().camera_backend.empty());
}
