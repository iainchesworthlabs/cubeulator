// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once

#include <string>

namespace cube::platform::system_name {

// The operating system the app is running on, its version, and the processor it
// is running on, for the text of a fault report: "Windows 11 Version 24H2
// (x86_64)". Nothing decides anything by it: what differs between platforms is
// data in platform_info.hpp.
[[nodiscard]] std::string current();

}  // namespace cube::platform::system_name
