// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
// Catch2's usual Catch2::Catch2WithMain auto-generates main(), but Qt's
// meta-object machinery (signals/slots, NOTIFY properties) needs a
// QCoreApplication constructed first - so this target links plain
// Catch2::Catch2 and supplies that main() itself instead.
#include <catch2/catch_session.hpp>

#include <QCoreApplication>
#include <QSettings>
#include <QTemporaryDir>
#include <QtGlobal>

int main(int argc, char* argv[]) {
    // What the controllers keep goes in directories of this process's own, not in
    // the developer's: settings, and the app's data folder, where teaching mode's
    // learners are kept as soon as one is changed.
    QCoreApplication::setOrganizationName("Cubeulator");
    QCoreApplication::setApplicationName("Cubeulator-controller-tests");
    QSettings::setDefaultFormat(QSettings::IniFormat);
    const QTemporaryDir settings_dir;
    QSettings::setPath(QSettings::IniFormat, QSettings::UserScope, settings_dir.path());
    const QTemporaryDir data_dir;
    if (!qEnvironmentVariableIsSet("CUBEULATOR_DATA_DIR")) {
        qputenv("CUBEULATOR_DATA_DIR", data_dir.path().toLocal8Bit());
    }

    QCoreApplication app(argc, argv);
    return Catch::Session().run(argc, argv);
}
