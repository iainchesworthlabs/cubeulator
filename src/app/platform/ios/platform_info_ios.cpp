// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
#include "interfaces/platform_info.hpp"

#include <sys/utsname.h>

#include <cstdlib>
#include <string_view>

namespace cube::platform::platform_info {

namespace {

// An iPad is a family's, an iPhone (or an iPod) one person's. The model's name
// says which: "iPad14,1", "iPhone15,2". A simulator's own name is the
// computer's, and it gives the model it stands for in its environment.
[[nodiscard]] DeviceKind this_device() {
    utsname system_name{};
    const char* model = std::getenv("SIMULATOR_MODEL_IDENTIFIER");
    if (model == nullptr && uname(&system_name) == 0) {
        model = system_name.machine;
    }
    return model != nullptr && std::string_view(model).starts_with("iPad") ? DeviceKind::family
                                                                           : DeviceKind::one_person;
}

}  // namespace

PlatformInfo current() {
    // iOS effectively has just the one real choice.
    return PlatformInfo{
        .is_mobile = true,
        .camera_switch_on_scan_screen = true,
        .graphics_backends = {{.key = "metal", .label = "Metal"}},
        .automatic_graphics_backends = {},
        .software_graphics_api = {},
        .japanese_faces = {"Hiragino Sans", "Hiragino Kaku Gothic ProN"},
        .chinese_faces = {"PingFang SC", "Heiti SC"},
        .camera_backend = "AVFoundation",
        .device_kind = this_device(),
    };
}

}  // namespace cube::platform::platform_info
