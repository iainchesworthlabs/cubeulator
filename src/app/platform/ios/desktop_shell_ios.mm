// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
// iOS: the idle timer, which dims and then locks the screen when nobody touches
// it. A person following a solve has both hands on the cube. The system owns the
// window and the process's identity, so the rest of the interface does nothing.
#include "interfaces/desktop_shell.hpp"

#import <UIKit/UIKit.h>

namespace cube::platform::desktop_shell {

namespace {

// Called on the main thread, which is where Qt runs the GUI on iOS and where
// UIKit wants this property set.
class IosKeepAwake final : public KeepAwakeBackend {
public:
    void acquire() override {
        UIApplication.sharedApplication.idleTimerDisabled = YES;
        report(true);
    }

    void release() override { UIApplication.sharedApplication.idleTimerDisabled = NO; }
};

}  // namespace

std::unique_ptr<KeepAwakeBackend> make_keep_awake_backend() {
    return std::make_unique<IosKeepAwake>();
}

std::string apply_process_identity(std::string_view /*app_user_model_id*/) {
    return {};
}

bool start_again(std::span<const std::string> /*arguments*/) {
    return false;
}

Traits traits() noexcept {
    return Traits{};
}

}  // namespace cube::platform::desktop_shell
