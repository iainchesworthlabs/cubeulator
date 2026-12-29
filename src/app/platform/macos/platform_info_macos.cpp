// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
#include "interfaces/platform_info.hpp"

namespace cube::platform::platform_info {

PlatformInfo current() {
    return PlatformInfo{
        .is_mobile = false,
        .graphics_backends = {{.key = "metal", .label = "Metal"}, {.key = "opengl", .label = "GL"}},
        .automatic_graphics_backends = {},
        .software_graphics_api = {},
        .japanese_faces = {"Hiragino Sans", "Hiragino Kaku Gothic ProN"},
        .chinese_faces = {"PingFang SC", "Heiti SC"},
        .camera_backend = "AVFoundation",
        // A computer at home is usually shared.
        .device_kind = DeviceKind::family,
    };
}

}  // namespace cube::platform::platform_info
