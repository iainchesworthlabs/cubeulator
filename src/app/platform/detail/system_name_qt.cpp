// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
// One definition for every platform: Qt asks each system for its own name.
#include "interfaces/system_name.hpp"

#include <QString>
#include <QSysInfo>

namespace cube::platform::system_name {

std::string current() {
    return QStringLiteral("%1 (%2)")
        .arg(QSysInfo::prettyProductName(), QSysInfo::currentCpuArchitecture())
        .toStdString();
}

}  // namespace cube::platform::system_name
