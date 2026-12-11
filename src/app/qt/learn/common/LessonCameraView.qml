// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
import QtQuick
import Cubeulator

// The camera's picture on a lesson, for a panel that is reading or following the
// learner's cube (AppState.useLessonCamera). It fills the item and crops what
// does not fit, shown the way a mirror shows it when the camera faces the
// person, as the scan screen does.
Item {
    id: view

    property bool mirrored: CameraController.previewMirrored

    // For drawing over the picture: a point of the frame (DirectScan.stickerPoints)
    // is at frameLeft + x * frameScale, frameTop + y * frameScale, before any
    // mirroring.
    readonly property real frameScale: DirectScan.frameWidth > 0
        ? Math.max(width / DirectScan.frameWidth, height / DirectScan.frameHeight) : 1
    readonly property real frameLeft: (width - DirectScan.frameWidth * frameScale) / 2
    readonly property real frameTop: (height - DirectScan.frameHeight * frameScale) / 2

    clip: true
    // The picture is of the object in the hand: a right-to-left language does
    // not turn it round.
    LayoutMirroring.enabled: false
    LayoutMirroring.childrenInherit: true
    Accessible.role: Accessible.Graphic
    Accessible.name: qsTrId("scan.a11y.preview")

    Image {
        anchors.fill: parent
        fillMode: Image.PreserveAspectCrop
        cache: false
        mirror: view.mirrored
        source: DirectScan.frameSeq > 0 ? "image://scanFrame/latest#" + DirectScan.frameSeq : ""
    }
}
