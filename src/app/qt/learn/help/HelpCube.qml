// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
import QtQuick
import Cubeulator

// The cube Help is about, as the learner holds it (LessonHelp.cube): the piece
// to work on in its colours with the rest greyed, or, once the turns are shown,
// all of it, with the layer to turn leaning the way it goes. It can be looked
// round by dragging (it comes back when let go) or with the arrow keys once Tab
// has reached it.
Item {
    id: root

    // The turn to lean towards, "R1", or "" for none.
    property string guide: ""
    property string description: ""
    // The objectName of the cube itself, which is what is dragged and focused.
    property string cubeName: "help.cube"

    readonly property var picture: LessonHelp.cube
    readonly property bool twoByTwo: picture.size === 2
    readonly property Item view: loader.item
    readonly property bool playing: view !== null && view.playing

    // A turn asked for with play() has been shown.
    signal movePlayed()

    // Turns a layer all the way, "R1". A turn still under way lands first.
    function play(turn) {
        if (view === null || turn.length !== 2)
            return false;
        const side = turn.charAt(0);
        const turns = Number(turn.charAt(1));
        return twoByTwo ? view.playMove(side, 0, 0, turns) : view.playMove(side, turns);
    }
    function finishPlaying() {
        if (view !== null)
            view.finishPlaying();
    }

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
    // The grey of the lesson drawings (art/ArtCube.qml). A trace of colour is
    // left on what is greyed, so that the cube can still be matched against the
    // one in the hand.
    readonly property color grey: Theme.effectiveDark ? "#5A5655" : "#8F8B8A"
    function towardsGrey(c, amount) {
        return Qt.rgba(c.r + (grey.r - c.r) * amount, c.g + (grey.g - c.g) * amount,
                       c.b + (grey.b - c.b) * amount, 1);
    }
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
                          : level === 1 ? towardsGrey(colour, 0.65) : towardsGrey(colour, 0.92));
            }
            out[side] = list;
        }
        return out;
    }

    // How far the arrow keys have turned it.
    property real keyYaw: 0
    property real keyPitch: 0
    readonly property real homeYaw: picture.yaw ?? -32
    readonly property real homePitch: picture.pitch ?? 28
    onHomeYawChanged: {
        keyYaw = 0;
        keyPitch = 0;
    }
    function turnView(yaw, pitch) {
        keyYaw += yaw;
        keyPitch = Math.max(-90 - homePitch, Math.min(90 - homePitch, keyPitch + pitch));
    }

    // The cube is the same way round in every language.
    LayoutMirroring.enabled: false
    LayoutMirroring.childrenInherit: true

    Loader {
        id: loader
        anchors.fill: parent
        active: root.painting !== null
        sourceComponent: root.twoByTwo ? two : three
    }
    Connections {
        target: root.view
        function onMovePlayed() { root.movePlayed(); }
    }

    Component {
        id: three
        Cube3DView {
            id: cube3
            objectName: root.cubeName
            interactive: true
            dragTurnsView: true
            autoRotate: false
            // The colours here are matched against a real cube.
            evenLight: true
            shaderStyle: SettingsState.shaderStyleIndex
            showStats: SettingsState.statsForNerds
            homeRotation: Qt.vector3d(0, 0, 0)
            viewPitch: root.homePitch + root.keyPitch
            viewYaw: root.homeYaw + root.keyYaw
            faceletColors: root.painting
            guideFace: root.guide.charAt(0)
            guideTurns: root.guide === "" ? 1 : Number(root.guide.charAt(1))
            guideDim: 0.45

            activeFocusOnTab: true
            Accessible.role: Accessible.Graphic
            Accessible.name: qsTrId("learn.lesson.cubeName")
            Accessible.description: root.description
            Accessible.focusable: true
            Keys.onLeftPressed: root.turnView(30, 0)
            Keys.onRightPressed: root.turnView(-30, 0)
            Keys.onUpPressed: root.turnView(0, 30)
            Keys.onDownPressed: root.turnView(0, -30)

            HoverHandler {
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
            interactive: true
            dragTurnsView: true
            autoRotate: false
            evenLight: true
            shaderStyle: SettingsState.shaderStyleIndex
            showStats: SettingsState.statsForNerds
            homeRotation: Qt.vector3d(0, 0, 0)
            viewPitch: root.homePitch + root.keyPitch
            viewYaw: root.homeYaw + root.keyYaw
            faceletColors: root.painting
            guideFace: root.guide.charAt(0)
            guideTurns: root.guide === "" ? 1 : Number(root.guide.charAt(1))
            guideDim: 0.45

            activeFocusOnTab: true
            Accessible.role: Accessible.Graphic
            Accessible.name: qsTrId("learn.lesson.cubeName")
            Accessible.description: root.description
            Accessible.focusable: true
            Keys.onLeftPressed: root.turnView(30, 0)
            Keys.onRightPressed: root.turnView(-30, 0)
            Keys.onUpPressed: root.turnView(0, 30)
            Keys.onDownPressed: root.turnView(0, -30)

            HoverHandler {
                cursorShape: cube2.dragging ? Qt.ClosedHandCursor : Qt.OpenHandCursor
            }
            FocusRing {}
        }
    }
}
