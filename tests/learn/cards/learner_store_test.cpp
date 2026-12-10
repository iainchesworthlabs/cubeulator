// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
// The people learning on this device (LearnerStore).
#include "learn/cards/learner_store.hpp"

#include <catch2/catch_test_macros.hpp>

#include <QString>
#include <QVariantMap>

TEST_CASE("there is always someone learning", "[learn][learners]") {
    const cube::app::LearnerStore store;
    REQUIRE(store.learners().size() == 1);
    CHECK(store.current() == store.learners().front().toMap());
    CHECK(store.deviceKind() == QStringLiteral("family"));
    CHECK(store.opensOn() == QStringLiteral("path"));
}
