// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
import QtQuick
import Cubeulator

// The cube as a lesson leaves it (cube::teach::goal): the stickers that matter
// in colour, the rest grey. Seen from wherever shows what the lesson makes -
// from underneath for the white cross and the white side.
//
// Where it is interactive it can be looked round, by dragging (it comes back
// when let go) or with the arrow keys once Tab has reached it.
Item {
    id: root

    // A Learn.Lesson.
    property int lesson: Learn.lesson
    property bool interactive: false
    // The objectName of the cube itself, which is what is dragged and focused.
    property string cubeName: ""

    // The lessons of the 2x2 come after the 3x3's.
    readonly property bool twoByTwo: lesson >= Learn.Meet2

    // Where the goal is looked at from, as Cube3DView.viewPitch and viewYaw. A
    // pitch under zero looks from underneath, which is where the white goes.
    function viewOf(number) {
        switch (number) {
        case Learn.Daisy:
        case Learn.YellowCross:
            return { pitch: 52, yaw: -28 };
        case Learn.WhiteCross:
        case Learn.WhiteCorners:
        case Learn.WhiteSide2:
            return { pitch: -44, yaw: -32 };
        case Learn.MatchEdges:
        case Learn.PlaceCorners3:
        case Learn.PlaceCorners2:
            return { pitch: 38, yaw: -32 };
        }
        return { pitch: 24, yaw: -32 };
    }
    readonly property var view: viewOf(lesson)
    readonly property bool fromBelow: view.pitch < 0
    readonly property string viewWords: fromBelow ? qsTrId("learn.lesson.goalUnderneath")
                                                  : qsTrId("learn.lesson.goal")

    // How far the arrow keys have turned it from there.
    property real keyYaw: 0
    property real keyPitch: 0
    onLessonChanged: {
        keyYaw = 0;
        keyPitch = 0;
    }

    // Learn.goalStickers with each colour name swapped for its colour, and grey
    // for a sticker the lesson does not care about. Theme names its stickers
    // from a white-on-top cube: faceU is white and faceD yellow.
    function painted(sides) {
        var colours = { White: Theme.faceU, Yellow: Theme.faceD, Green: Theme.faceF,
                        Blue: Theme.faceB, Orange: Theme.faceL, Red: Theme.faceR };
        var out = {};
        for (var side in sides) {
            var names = sides[side];
            var list = [];
            for (var i = 0; i < names.length; ++i)
                list.push(names[i] === "" ? root.unimportant : colours[names[i]]);
            out[side] = list;
        }
        return out;
    }
    // The grey of the lesson drawings (art/ArtCube.qml), which sit beside it.
    readonly property color unimportant: Theme.effectiveDark ? "#5A5655" : "#8F8B8A"
    readonly property var painting: painted(Learn.goalStickers(lesson))

    // The cube is the same way round in every language.
    LayoutMirroring.enabled: false
    LayoutMirroring.childrenInherit: true

    function turnView(yaw, pitch) {
        keyYaw += yaw;
        keyPitch = Math.max(-90 - view.pitch, Math.min(90 - view.pitch, keyPitch + pitch));
    }

    Loader {
        anchors.fill: parent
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
            viewPitch: root.view.pitch + root.keyPitch
            viewYaw: root.view.yaw + root.keyYaw
            faceletColors: root.painting

            activeFocusOnTab: root.interactive
            Accessible.role: Accessible.Graphic
            Accessible.name: qsTrId("learn.lesson.cubeName")
            Accessible.description: root.viewWords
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
            viewPitch: root.view.pitch + root.keyPitch
            viewYaw: root.view.yaw + root.keyYaw
            faceletColors: root.painting

            activeFocusOnTab: root.interactive
            Accessible.role: Accessible.Graphic
            Accessible.name: qsTrId("learn.lesson.cubeName")
            Accessible.description: root.viewWords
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
