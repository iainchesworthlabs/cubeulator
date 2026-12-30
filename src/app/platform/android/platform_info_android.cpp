// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
#include "interfaces/platform_info.hpp"

namespace cube::platform::platform_info {

PlatformInfo current() {
    return PlatformInfo{
        .is_mobile = true,
        .graphics_backends = {{.key = "vulkan", .label = "Vulkan"},
                              {.key = "opengl", .label = "GLES"}},
        .automatic_graphics_backends = {},
        .software_graphics_api = {},
        .japanese_faces = {"Noto Sans CJK JP", "Noto Sans JP", "Source Han Sans JP"},
        .chinese_faces =
            {
                "Noto Sans CJK SC",
                "Noto Sans SC",
                "Source Han Sans SC",
                "WenQuanYi Micro Hei",
            },
        .camera_backend = {},
        // Taken for a phone: nothing here tells a tablet apart yet.
        .device_kind = DeviceKind::one_person,
    };
}

}  // namespace cube::platform::platform_info
