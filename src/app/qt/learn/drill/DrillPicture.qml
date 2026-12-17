// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
import QtQuick
import Cubeulator

// A picture of the learner's own cube (LessonDrill.cube), as they hold it, with
// the layer to turn leaning the way it goes. It is a picture: it does not turn
// under a finger, and says that it is one, so that nobody swipes it and thinks
// that was the turn.
Item {
    id: root

    // The turn to lean towards ("R1"), or "".
    property string guide: ""
    // Under the cube, saying what it is.
    property string label: qsTrId("learn.drill.picture")

    readonly property var picture: LessonDrill.cube
    readonly property var painting: DrillWords.painted(picture)
    readonly property bool twoByTwo: picture.size === 2

    // The cube is the same way round in every language.
    LayoutMirroring.enabled: false
    LayoutMirroring.childrenInherit: true

    Loader {
        id: loader
        width: Math.max(0, Math.min(480, root.width, root.height - tag.height - Theme.space1))
        height: width
        anchors.horizontalCenter: parent.horizontalCenter
        y: Math.max(0, Math.round((root.height - tag.height - Theme.space1 - height) / 2))
        active: root.painting !== null
        sourceComponent: root.twoByTwo ? two : three
    }

    Rectangle {
        id: tag
        visible: root.label !== ""
        anchors.horizontalCenter: parent.horizontalCenter
        anchors.bottom: parent.bottom
        width: Math.min(tagWords.implicitWidth + 2 * Theme.space3, root.width)
        height: visible ? tagWords.implicitHeight + Theme.space2 : 0
        radius: height / 2
        color: Theme.paper
        border.width: 1
        border.color: Theme.outline
        Text {
            id: tagWords
            objectName: "drill.pictureTag"
            anchors.centerIn: parent
            width: Math.min(implicitWidth, parent.width - 2 * Theme.space2)
            horizontalAlignment: Text.AlignHCenter
            fontSizeMode: Text.HorizontalFit; minimumPixelSize: Theme.px(9)
            font.family: Theme.fontHeading; font.weight: Font.Bold; font.pixelSize: Theme.px(13)
            color: Theme.ink
            text: root.label
            Accessible.ignored: true
        }
    }

    Component {
        id: three
        Cube3DView {
            objectName: "drill.pictureCube"
            interactive: false
            autoRotate: false
            // The colours are matched against a real cube.
            evenLight: true
            shaderStyle: SettingsState.shaderStyleIndex
            showStats: SettingsState.statsForNerds
            homeRotation: Qt.vector3d(0, 0, 0)
            viewPitch: root.picture.pitch ?? 28
            viewYaw: root.picture.yaw ?? -32
            faceletColors: root.painting
            guideFace: root.guide.charAt(0)
            guideTurns: root.guide === "" ? 1 : Number(root.guide.charAt(1))
            // Less than elsewhere: a white sticker sat far back looks grey, and
            // these colours are matched against a real cube.
            guideDim: 0.2
            Accessible.role: Accessible.Graphic
            Accessible.name: root.label
            Accessible.description: DrillWords.turn(root.guide)
        }
    }
    Component {
        id: two
        CubeNView {
            objectName: "drill.pictureCube"
            size: 2
            interactive: false
            autoRotate: false
            evenLight: true
            shaderStyle: SettingsState.shaderStyleIndex
            showStats: SettingsState.statsForNerds
            homeRotation: Qt.vector3d(0, 0, 0)
            viewPitch: root.picture.pitch ?? 28
            viewYaw: root.picture.yaw ?? -32
            faceletColors: root.painting
            guideFace: root.guide.charAt(0)
            guideTurns: root.guide === "" ? 1 : Number(root.guide.charAt(1))
            guideDim: 0.2
            Accessible.role: Accessible.Graphic
            Accessible.name: root.label
            Accessible.description: DrillWords.turn(root.guide)
        }
    }
}
