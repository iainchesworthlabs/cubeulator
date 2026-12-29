// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
import QtQuick
import Cubeulator

// The scan screen: the camera, a dot on each sticker of the side in view,
// and a chip for every side read so far.
//
// The picture is shown the way a mirror shows it, so the cube moves on screen
// the way the hand moves it (CameraController.previewMirrored: a front or
// unknown camera, never a rear one). That is the only mirroring there is.
// The frame that is read is the camera's own, and the chips are made from it:
// a chip has to match the cube in the user's hand when they turn it to look,
// and a mirror image of a side never matches the side itself in any
// orientation.
Item {
    id: root

    readonly property var sides: DirectScan.sides
    readonly property var points: DirectScan.stickerPoints
    // The cube's size: a side is size x size stickers, nine for a 3x3.
    readonly property int size: DirectScan.size
    readonly property bool cubeInView: points.length === size * size
    // The cube is read. This screen stays up for a beat so the last side is
    // seen arriving and all six are seen confirmed; AppState moves on once
    // the solution is ready.
    readonly property bool complete: DirectScan.complete
    // The camera could not be started (refused, absent, in use) and nothing is
    // starting it again. Nothing is running to start over from; the way on is
    // to ask for the camera again.
    readonly property bool cameraFailed: DirectScan.cameraError !== "" && !DirectScan.starting

    readonly property color good: "#3FE05A"

    // Whether the picture is shown the way a mirror shows it: the camera
    // faces the user, so it is, unless it is a rear one. A property of the
    // screen, not just a read of the controller, so the screen can be seen
    // both ways without a camera of each kind.
    property bool mirrored: CameraController.previewMirrored

    // The preview fills the screen and crops what does not fit; sticker
    // points arrive in frame pixels and are mapped through the same crop.
    readonly property real frameScale: DirectScan.frameWidth > 0
        ? Math.max(width / DirectScan.frameWidth, height / DirectScan.frameHeight) : 1
    readonly property real frameLeft: (width - DirectScan.frameWidth * frameScale) / 2
    readonly property real frameTop: (height - DirectScan.frameHeight * frameScale) / 2

    // A cube colour, from the name the controller gives it.
    function colourName(name) {
        switch (name) {
        case "white": return qsTrId("colour.white");
        case "yellow": return qsTrId("colour.yellow");
        case "green": return qsTrId("colour.green");
        case "blue": return qsTrId("colour.blue");
        case "orange": return qsTrId("colour.orange");
        case "red": return qsTrId("colour.red");
        }
        return "";
    }

    // The corner to show, by the colours of its three sides, when the scan
    // knows one; empty otherwise.
    readonly property string settlingText: {
        const corner = DirectScan.settlingCorner;
        if (corner.length !== 3)
            return "";
        return qsTrId("scan.guide.ambiguousCorner")
            .arg(colourName(corner[0])).arg(colourName(corner[1])).arg(colourName(corner[2]));
    }

    // A number in the reader's own digits.
    function digits(n) { return Qt.locale(Qt.uiLanguage).toString(n); }

    // Why the camera did not start, in the app's language (the library's own English is
    // what DirectScan.cameraError keeps, for the logs and the tests).
    readonly property string cameraErrorWords: {
        switch (DirectScan.cameraErrorCode) {
        case "notFound": return qsTrId("scan.camera.error.notFound");
        case "startFailed": return qsTrId("scan.camera.error.startFailed");
        }
        return DirectScan.cameraError;
    }

    readonly property string headline: {
        if (DirectScan.cameraError !== "")
            return qsTrId("scan.title.cameraUnavailable");
        if (complete)
            return qsTrId("scan.title.complete");
        if (!DirectScan.running)
            return qsTrId("scan.title.starting");
        return qsTrId("scan.title.progress").arg(digits(DirectScan.sidesRead));
    }
    readonly property string guidance: {
        if (DirectScan.cameraError !== "")
            return cameraErrorWords;
        if (complete)
            return qsTrId("scan.guide.complete");
        if (!DirectScan.running)
            return "";
        if (DirectScan.settingUp)
            return qsTrId("scan.guide.settling");
        if (DirectScan.ambiguous) {
            // Said by colour when the cubes the six sides make differ at one
            // corner more than another: showing that corner settles it.
            if (settlingText !== "")
                return settlingText;
            return qsTrId("scan.guide.ambiguous");
        }
        if (DirectScan.conflicted)
            return qsTrId("scan.guide.conflict");
        if (DirectScan.reading)
            return qsTrId("scan.guide.reading");
        if (cubeInView)
            return qsTrId("scan.guide.inView");
        if (DirectScan.sidesRead === 0)
            return qsTrId("scan.guide.first");
        return qsTrId("scan.guide.next");
    }

    // ---- for a screen reader and the keyboard ----------------------------------
    // Entering the screen says what it is (the headline), Esc is Cancel, and a
    // change of the headline or the guidance - what a person looking at the
    // screen would see change - is said. A camera that will not start is the
    // one thing that stops the person, and interrupts.
    focus: true
    Component.onCompleted: forceActiveFocus()
    Keys.onEscapePressed: AppState.goLaunch()
    Keys.onBackPressed: AppState.goLaunch()
    Accessible.role: Accessible.Pane
    Accessible.name: root.headline
    Announcer {
        lead: root.headline
        message: root.guidance
        assertive: root.cameraFailed
        settle: 500
    }

    Rectangle { anchors.fill: parent; color: "#141312" }

    // The camera and the dots on it are one picture and flip together, about
    // its middle, so a dot stays on its sticker. The status, the chips and the
    // buttons are not part of it and are never flipped.
    Item {
        id: video
        objectName: "scan.video"
        anchors.fill: parent
        // Live video: what it shows is in the status panel, which is read.
        Accessible.role: Accessible.Graphic
        Accessible.name: qsTrId("scan.a11y.preview")
        transform: Scale {
            origin.x: video.width / 2
            xScale: root.mirrored ? -1 : 1
        }

        Image {
            objectName: "scan.picture"
            anchors.fill: parent
            fillMode: Image.PreserveAspectCrop
            cache: false
            // Nothing to show until the camera has delivered a frame.
            source: DirectScan.frameSeq > 0 ? "image://scanFrame/latest#" + DirectScan.frameSeq : ""
        }

        // One dot per sticker: yellow when the side is seen, green while it
        // counts. Placed in frame pixels, as the container flips them.
        Repeater {
            model: root.size * root.size
            delegate: Rectangle {
                objectName: "scan.dot"
                readonly property var point: root.cubeInView ? root.points[index] : Qt.point(0, 0)
                visible: root.cubeInView
                // 14 for a 3x3, smaller for the smaller stickers of a bigger cube.
                width: Math.round(Math.max(8, 42 / root.size)); height: width; radius: width / 2
                x: root.frameLeft + point.x * root.frameScale - width / 2
                y: root.frameTop + point.y * root.frameScale - height / 2
                // Where colour is not to be the only sign: a ring while the
                // side is only seen, a disc while it counts.
                readonly property bool hollow: Theme.colourMarks && !DirectScan.reading
                color: hollow ? "transparent" : (DirectScan.reading ? root.good : "#FFD21F")
                border.color: hollow ? "#FFD21F" : "#141312"; border.width: hollow ? 3 : 2
            }
        }

        // Two or three sides seen at an angle, which no side square to the camera
        // is among: a dot on each sticker of each, one colour to a side, so that a
        // corner is marked as a side is. They are not the yellow and green of a side
        // square to the camera, so that a corner is told from one at a glance.
        Repeater {
            model: root.cubeInView ? [] : DirectScan.cornerPoints
            delegate: Item {
                id: cornerSide
                required property int index
                required property var modelData
                readonly property color tint: ["#4CC9F0", "#C39BFF", "#FF8FD0"][index % 3]

                Repeater {
                    model: cornerSide.modelData.length
                    delegate: Rectangle {
                        required property int index
                        objectName: "scan.cornerDot"
                        readonly property point at: cornerSide.modelData[index]
                        width: Math.round(Math.max(8, 42 / root.size)); height: width; radius: width / 2
                        x: root.frameLeft + at.x * root.frameScale - width / 2
                        y: root.frameTop + at.y * root.frameScale - height / 2
                        color: cornerSide.tint
                        border.color: "#141312"; border.width: 2
                    }
                }
            }
        }
    }

    // Status, top left.
    Rectangle {
        id: status
        objectName: "scan.status"
        x: Theme.space4; y: Theme.space4
        width: Math.min(root.width - 2 * Theme.space4, 520)
        height: statusColumn.height + 2 * Theme.space3
        radius: 8
        color: Qt.rgba(0.08, 0.075, 0.07, 0.78)
        Behavior on height { enabled: !Theme.reducedMotion; NumberAnimation { duration: 160; easing.type: Easing.OutCubic } }

        Column {
            id: statusColumn
            // Clear of the Help button beside it, and anchored, not placed at an x, so
            // that it changes sides with it.
            anchors.left: parent.left; anchors.leftMargin: Theme.space4
            y: Theme.space3
            width: parent.width - 2 * Theme.space4 - help.width + Theme.space2
            spacing: Theme.space1

            Text {
                text: root.headline
                width: parent.width
                wrapMode: Text.WordWrap
                color: root.complete ? root.good : "#F3F2F2"
                font.family: Theme.fontHeading; font.pixelSize: Theme.px(24); font.weight: Font.DemiBold
                Accessible.role: Accessible.Heading
                Accessible.name: text
                Behavior on color { enabled: !Theme.reducedMotion; ColorAnimation { duration: 220 } }
            }
            Text {
                width: parent.width
                visible: text !== ""
                text: root.guidance
                wrapMode: Text.WordWrap
                color: DirectScan.conflicted || DirectScan.cameraError !== "" ? "#FFB347" : "#D9D6D4"
                font.family: Theme.fontHeading; font.pixelSize: Theme.px(15)
            }
        }
    }

    // Help with the scan, in the corner of the status.
    AppButton {
        id: help
        objectName: "scan.help"
        anchors.right: status.right; anchors.rightMargin: Theme.space1
        anchors.top: status.top; anchors.topMargin: Theme.space1
        width: 44; height: 44
        overCamera: true
        variant: "secondary"; leadingIcon: "help-circle"
        accessibleName: qsTrId("common.help")
        onClicked: AppState.openHelp("scanning")
    }

    // A recording is never silent. This shows only when a developer has
    // turned recording on; the app stores nothing otherwise.
    Rectangle {
        visible: DirectScan.recordingRoot !== ""
        anchors.right: parent.right; anchors.top: parent.top
        anchors.margins: Theme.space4
        width: recordingRow.width + 2 * Theme.space3
        height: recordingRow.height + 2 * Theme.space2
        radius: 6
        color: Qt.rgba(0.08, 0.075, 0.07, 0.78)

        Row {
            id: recordingRow
            anchors.centerIn: parent
            spacing: Theme.space2
            Rectangle {
                width: 10; height: 10; radius: 5
                anchors.verticalCenter: parent.verticalCenter
                color: "#E5484D"
            }
            Text {
                text: qsTrId("scan.dev.recording").arg(DirectScan.recordingRoot)
                color: "#F3F2F2"
                font.family: Theme.fontMono; font.pixelSize: Theme.px(12)
            }
        }
    }

    // The size of the cube being scanned: found from the cube in view (Auto, the
    // default) or chosen here, which stands until Auto is chosen again. A change
    // starts the scan over.
    Row {
        objectName: "scan.sizes"
        anchors.horizontalCenter: parent.horizontalCenter
        anchors.bottom: chips.top
        anchors.bottomMargin: Theme.space3
        spacing: Theme.space2
        visible: !root.complete && !root.cameraFailed
        Accessible.role: Accessible.Grouping
        Accessible.name: qsTrId("entry.size.label")

        // The size is found from the cube until a size is chosen; this goes back to
        // finding it.
        AppButton {
            objectName: "scan.size.auto"
            height: 36
            overCamera: true
            variant: DirectScan.autoSize ? "primary" : "secondary"
            checkable: true
            checked: DirectScan.autoSize
            text: qsTrId("scan.size.auto")
            onClicked: DirectScan.useAutoSize()
        }
        Repeater {
            model: [2, 3, 4, 5]
            AppButton {
                objectName: "scan.size." + modelData
                height: 36
                overCamera: true
                // Not while the size is being found: then DirectScan.size is the size found so
                // far, and Auto is the choice that stands, not the size beside it as well.
                variant: !DirectScan.autoSize && modelData === DirectScan.size ? "primary" : "secondary"
                checkable: true
                checked: !DirectScan.autoSize && modelData === DirectScan.size
                text: qsTrId("entry.size.option").arg(modelData)
                onClicked: DirectScan.size = modelData
            }
        }
    }

    // The sides read so far, in the order they were first shown, each as the
    // camera last saw it. Colours are the measured ones, not tidy swatches.
    Row {
        id: chips
        objectName: "scan.chips"
        anchors.horizontalCenter: parent.horizontalCenter
        anchors.bottom: buttons.top
        anchors.bottomMargin: Theme.space4
        spacing: Theme.space3

        readonly property real chip: Math.max(48, Math.min(96, (root.width - 2 * Theme.space4 - 5 * spacing) / 6))

        Repeater {
            model: 6
            delegate: Rectangle {
                id: chipFrame
                readonly property int slot: index
                readonly property var side: slot < root.sides.length ? root.sides[slot] : null
                readonly property bool filled: side !== null
                // The first empty chip is where the side being held will land.
                readonly property bool next: !filled && slot === root.sides.length
                readonly property bool inView: filled && side.inView && !root.complete

                width: chips.chip; height: chips.chip
                radius: 6
                color: Qt.rgba(0.08, 0.075, 0.07, 0.85)
                border.width: root.complete || inView ? 3 : 1
                border.color: root.complete ? root.good : inView ? "#F3F2F2" : Qt.rgba(1, 1, 1, 0.25)
                Behavior on border.color { enabled: !Theme.reducedMotion; ColorAnimation { duration: 220 } }

                // Nine coloured squares to the eye; to a screen reader, which side
                // it is and whether it has been read. (The colours themselves are
                // what the camera measured, not a name to speak.)
                Accessible.role: Accessible.Graphic
                Accessible.name: !filled ? qsTrId("scan.a11y.chipEmpty").arg(slot + 1)
                    : (inView ? qsTrId("scan.a11y.chipInView") : qsTrId("scan.a11y.chipRead"))
                          .arg(slot + 1).arg("").trim()

                // A side arriving (a still chip, with reduced motion).
                onFilledChanged: if (filled && !Theme.reducedMotion) arrive.restart()
                SequentialAnimation {
                    id: arrive
                    NumberAnimation { target: chipFrame; property: "scale"; from: 0.8; to: 1.08; duration: 130; easing.type: Easing.OutQuad }
                    NumberAnimation { target: chipFrame; property: "scale"; to: 1.0; duration: 110; easing.type: Easing.InOutQuad }
                }

                // All six confirmed: a ripple along the row.
                Connections {
                    target: root
                    function onCompleteChanged() {
                        if (root.complete && !Theme.reducedMotion)
                            confirm.restart();
                    }
                }
                SequentialAnimation {
                    id: confirm
                    PauseAnimation { duration: 260 + chipFrame.slot * 70 }
                    NumberAnimation { target: chipFrame; property: "scale"; to: 1.1; duration: 120; easing.type: Easing.OutQuad }
                    NumberAnimation { target: chipFrame; property: "scale"; to: 1.0; duration: 160; easing.type: Easing.InOutQuad }
                }

                Grid {
                    anchors.centerIn: parent
                    columns: root.size
                    spacing: root.size > 5 ? 1 : 2
                    visible: chipFrame.filled
                    Repeater {
                        model: root.size * root.size
                        delegate: Rectangle {
                            width: (chips.chip - 16 - (root.size - 3) * 2) / root.size; height: width
                            radius: 2
                            color: chipFrame.filled ? chipFrame.side.colors[index] : "transparent"
                        }
                    }
                }

                // The side being held, filling towards counting.
                Rectangle {
                    visible: chipFrame.next && DirectScan.captureProgress > 0
                    x: 6; y: parent.height - 6 - height
                    height: 5; radius: 2.5
                    width: (parent.width - 12) * DirectScan.captureProgress
                    color: root.good
                }
            }
        }
    }

    Row {
        id: buttons
        objectName: "scan.buttons"
        anchors.horizontalCenter: parent.horizontalCenter
        anchors.bottom: parent.bottom
        anchors.bottomMargin: Theme.space4
        spacing: Theme.space3

        AppButton {
            height: 42
            overCamera: true
            variant: "secondary"; text: qsTrId("common.cancel")
            onClicked: AppState.goLaunch()
        }
        // Six sides are in and they make no cube (or one the person doubts): look
        // at what was read and put right what the camera misread.
        AppButton {
            objectName: "scan.checkColours"
            height: 42
            overCamera: true
            visible: DirectScan.reviewable && !root.cameraFailed
            variant: DirectScan.conflicted ? "primary" : "secondary"
            text: qsTrId("scan.checkColours")
            onClicked: AppState.reviewScan()
        }
        AppButton {
            height: 42
            overCamera: true
            visible: !root.complete && !root.cameraFailed
            variant: "secondary"; text: qsTrId("scan.startOver")
            enabled: DirectScan.sidesRead > 0
            onClicked: DirectScan.restart()
        }
        // Front and back, where the device has both and the person is holding
        // it (PlatformFacts.cameraSwitchOnScanScreen). A different camera is a
        // different picture of everything, so the scan begins again on it.
        // Not while one is still opening: DirectScan keeps the first.
        AppButton {
            objectName: "scan.switchCamera"
            height: 42
            overCamera: true
            visible: PlatformFacts.cameraSwitchOnScanScreen && CameraController.devices.length > 1
            enabled: !DirectScan.starting
            variant: "secondary"; text: qsTrId("scan.more.switchCamera")
            onClicked: {
                CameraController.selectNextDevice();
                DirectScan.start(CameraController.selectedDeviceId);
            }
        }
        // In place of Start again when the camera would not start: the same
        // start the screen made on entry (AppState.onScreenChanged), so a
        // permission now granted or a camera now free works without going
        // back to the launch screen.
        AppButton {
            objectName: "scan.retry"
            height: 42
            overCamera: true
            visible: root.cameraFailed
            variant: "primary"; text: qsTrId("common.tryAgain")
            onClicked: DirectScan.start(CameraController.selectedDeviceId)
        }
    }
}
