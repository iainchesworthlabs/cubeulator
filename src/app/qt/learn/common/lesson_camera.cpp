// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
#include "learn/common/lesson_camera.hpp"

#include "controllers/direct_scan.hpp"

#include <utility>

namespace cube::app {

LessonCamera::LessonCamera(DirectScan& scan, QObject* parent) : QObject(parent), scan_(scan) {}

void LessonCamera::scan(const QString& deviceId, int size) {
    // Whose the camera is comes first: the scan that finishes is read by it.
    setUse(Scan);
    scan_.setSize(size);
    scan_.start(deviceId);
}

void LessonCamera::watch(const QString& deviceId) {
    setUse(Watch);
    scan_.watch(deviceId);
}

void LessonCamera::stop() {
    if (use_ == Off) {
        return;
    }
    scan_.stop();
    setUse(Off);
}

void LessonCamera::forget() {
    stop();
    if (std::exchange(used_, false)) {
        // What a lesson read must not stay in the scanner, where the solve
        // screen's "Examine the colours" would find it.
        scan_.restart();
    }
    if (cube_.has_value()) {
        cube_.reset();
        emit cubeChanged();
    }
}

void LessonCamera::setUse(Use use) {
    used_ = used_ || use != Off;
    if (use == use_) {
        return;
    }
    use_ = use;
    emit useChanged();
}

void LessonCamera::takeScan() {
    cube_ = scan_.cubeN();
    if (!cube_.has_value()) {
        return;
    }
    emit cubeChanged();
    emit cubeScanned();
}

void LessonCamera::keepCube(std::optional<cube::nxn::NCube> cube) {
    if (cube == cube_) {
        return;
    }
    cube_ = std::move(cube);
    emit cubeChanged();
}

}  // namespace cube::app
