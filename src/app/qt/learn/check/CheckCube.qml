// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
import QtQuick
import Cubeulator

// A cube as LessonCheck pictures one: the stickers that matter in colour and
// the rest greyed, seen from where that shows. Where it is interactive it can be
// looked round, by dragging (it comes back when let go) or with the arrow keys
// once Tab has reached it, as the lesson's own cube is.
Item {
    id: root

    // LessonCheck.picture.
    property var picture: ({})
    property bool interactive: false
    // The objectName of the cube itself, which is what is dragged and focused.
    property string cubeName: ""
    property string name: ""
    property string description: ""

    readonly property bool twoByTwo: picture.size === 2

    // Theme names its stickers from a white-on-top cube: faceU is white and
    // faceD yellow.
    function colourOf(name) {
        switch (name) {
        case "White": return Theme.faceU;
        case "Yellow": return Theme.faceD;
        case "Green": return Theme.faceF;
        case "Blue": return Theme.faceB;
        case "Orange": return Theme.faceL;
        }
        return Theme.faceR;
    }
    // The grey of the lesson drawings (art/ArtCube.qml).
    readonly property color grey: Theme.effectiveDark ? "#5A5655" : "#8F8B8A"
    function towardsGrey(c, amount) {
        return Qt.rgba(c.r + (grey.r - c.r) * amount, c.g + (grey.g - c.g) * amount,
                       c.b + (grey.b - c.b) * amount, 1);
    }

    // Lit stickers in their colour and the rest grey, so that what matters
    // stands out. A 3x3's centres keep a soft colour, to find one's way round
    // by; a 2x2 has none, so the rest of the learner's own keeps a trace.
    readonly property var painting: {
        const colours = picture.colours;
        if (colours === undefined)
            return null;
        var out = {};
        for (var side in colours) {
            var list = [];
            for (var i = 0; i < colours[side].length; ++i) {
                const level = picture.light[side][i];
                const colour = Qt.color(colourOf(colours[side][i]));
                list.push(level === 2 ? colour
                          : level === 1 ? towardsGrey(colour, 0.55)
                          : twoByTwo && !picture.goal ? towardsGrey(colour, 0.82) : grey);
            }
            out[side] = list;
        }
        return out;
    }

    // How far the arrow keys have turned it.
    property real keyYaw: 0
    property real keyPitch: 0
    onPictureChanged: {
        keyYaw = 0;
        keyPitch = 0;
    }
    function turnView(yaw, pitch) {
        keyYaw += yaw;
        const from = picture.pitch ?? 0;
        keyPitch = Math.max(-90 - from, Math.min(90 - from, keyPitch + pitch));
    }

    // The cube is the same way round in every language.
    LayoutMirroring.enabled: false
    LayoutMirroring.childrenInherit: true

    Loader {
        anchors.fill: parent
        active: root.painting !== null
        sourceComponent: root.twoByTwo ? two : three
    }

    Component {
        id: three
        Cube3DView {
            id: cube3
            objectName: root.cubeName
            interactive: root.interactive
            dragTurnsView: true
            autoRotate: false
            // The colours here are matched against a real cube.
            evenLight: true
            shaderStyle: SettingsState.shaderStyleIndex
            homeRotation: Qt.vector3d(0, 0, 0)
            viewPitch: (root.picture.pitch ?? 0) + root.keyPitch
            viewYaw: (root.picture.yaw ?? 0) + root.keyYaw
            faceletColors: root.painting

            activeFocusOnTab: root.interactive
            Accessible.role: Accessible.Graphic
            Accessible.name: root.name
            Accessible.description: root.description
            Accessible.focusable: root.interactive
            Keys.onLeftPressed: root.turnView(30, 0)
            Keys.onRightPressed: root.turnView(-30, 0)
            Keys.onUpPressed: root.turnView(0, 30)
            Keys.onDownPressed: root.turnView(0, -30)

            HoverHandler {
                enabled: root.interactive
                cursorShape: cube3.dragging ? Qt.ClosedHandCursor : Qt.OpenHandCursor
            }
            FocusRing {}
        }
    }

    Component {
        id: two
        CubeNView {
            id: cube2
            objectName: root.cubeName
            size: 2
            interactive: root.interactive
            dragTurnsView: true
            autoRotate: false
            evenLight: true
            shaderStyle: SettingsState.shaderStyleIndex
            homeRotation: Qt.vector3d(0, 0, 0)
            viewPitch: (root.picture.pitch ?? 0) + root.keyPitch
            viewYaw: (root.picture.yaw ?? 0) + root.keyYaw
            faceletColors: root.painting

            activeFocusOnTab: root.interactive
            Accessible.role: Accessible.Graphic
            Accessible.name: root.name
            Accessible.description: root.description
            Accessible.focusable: root.interactive
            Keys.onLeftPressed: root.turnView(30, 0)
            Keys.onRightPressed: root.turnView(-30, 0)
            Keys.onUpPressed: root.turnView(0, 30)
            Keys.onDownPressed: root.turnView(0, -30)

            HoverHandler {
                enabled: root.interactive
                cursorShape: cube2.dragging ? Qt.ClosedHandCursor : Qt.OpenHandCursor
            }
            FocusRing {}
        }
    }
}
