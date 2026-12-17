// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
import QtQuick
import Cubeulator

// Check my cube while the camera reads: the picture, with a dot on each sticker
// it has found, what to do next, what to do if nothing happens, and the sides
// seen so far. "I've done it" and "Back to the lesson" are there all along, so
// that nobody is held here by a camera that cannot see their cube.
//
// Narrow (`takeover`): the camera takes over, with the words on it and the
// buttons under it. Wide: the camera sits beside what the lesson makes
// (`beside`), or above it where the panel is taller than it is wide, so that
// both are in view.
Item {
    id: root

    property bool beside: false
    property bool takeover: true
    signal iveDoneIt()
    signal back()

    readonly property int size: DirectScan.size
    readonly property var points: DirectScan.stickerPoints
    readonly property bool cubeInView: points.length === size * size

    readonly property string title: qsTrId("learn.check.looking.title")
    readonly property string sidesWords:
        qsTrId("learn.check.looking.sides").arg(CheckWords.digits(DirectScan.sidesRead))
    // Where there is little height, the instruction is enough.
    readonly property bool roomForTip: height >= 440

    Rectangle {
        id: camera
        width: root.beside ? Math.round(root.width * 0.56) : root.width
        height: root.beside ? root.height
              : root.takeover ? root.height - sheet.height : Math.round(root.height * 0.55)
        color: "#141312"

        LessonCameraView {
            id: view
            objectName: "check.camera"
            anchors.fill: parent

            // A point of the frame on screen, flipped when the picture is.
            function at(point) {
                const x = frameLeft + point.x * frameScale;
                return Qt.point(mirrored ? width - x : x, frameTop + point.y * frameScale);
            }

            // One dot per sticker: yellow when a side is seen, green while it
            // counts.
            Repeater {
                model: root.cubeInView ? root.size * root.size : 0
                delegate: Rectangle {
                    required property int index
                    readonly property point where: view.at(root.points[index] ?? Qt.point(0, 0))
                    width: 14; height: 14; radius: 7
                    x: where.x - width / 2
                    y: where.y - height / 2
                    color: DirectScan.reading ? "#3FE05A" : "#FFD21F"
                    border.color: "#141312"; border.width: 2
                }
            }
            // A corner of the cube: a dot on each sticker of each side of it,
            // one colour to a side.
            Repeater {
                model: root.cubeInView ? [] : DirectScan.cornerPoints
                delegate: Item {
                    id: side
                    required property int index
                    required property var modelData
                    Repeater {
                        model: side.modelData.length
                        delegate: Rectangle {
                            required property int index
                            readonly property point where: view.at(side.modelData[index])
                            width: 12; height: 12; radius: 6
                            x: where.x - width / 2
                            y: where.y - height / 2
                            color: ["#4CC9F0", "#C39BFF", "#FF8FD0"][side.index % 3]
                            border.color: "#141312"; border.width: 2
                        }
                    }
                }
            }
        }
    }

    // On the camera, where it has the whole screen: what to do.
    Rectangle {
        visible: root.takeover
        x: Theme.space3; y: Theme.space3
        width: root.width - 2 * Theme.space3
        height: overlay.height + 2 * Theme.space3
        radius: 8
        color: Qt.rgba(0.08, 0.075, 0.07, 0.82)

        Column {
            id: overlay
            x: Theme.space4; y: Theme.space3
            width: parent.width - 2 * Theme.space4
            spacing: Theme.space1

            Text {
                width: parent.width
                text: root.title
                wrapMode: Text.WordWrap
                color: "#F3F2F2"
                font.family: Theme.fontHeading; font.weight: Font.ExtraBold; font.pixelSize: Theme.px(22)
                Accessible.role: Accessible.Heading
                Accessible.name: text
            }
            Text {
                objectName: root.takeover ? "check.guidance" : ""
                width: parent.width
                text: CheckWords.looking
                wrapMode: Text.WordWrap
                color: "#F3F2F2"
                font.family: Theme.fontHeading; font.weight: Font.Bold; font.pixelSize: Theme.px(18)
            }
            Text {
                visible: root.roomForTip
                width: parent.width
                text: qsTrId("learn.check.looking.tip")
                wrapMode: Text.WordWrap
                color: "#D9D6D4"
                font.family: Theme.fontHeading; font.pixelSize: Theme.px(14)
            }
        }
    }

    // The sides read so far, each as the camera saw it, in six places. (An
    // inline component cannot see this file's ids, so it asks the scanner.)
    component Chips: Row {
        id: chips
        property real chip: 40
        spacing: 6

        Repeater {
            model: 6
            delegate: Rectangle {
                id: place
                required property int index
                readonly property var side:
                    index < DirectScan.sides.length ? DirectScan.sides[index] : null
                width: chips.chip; height: chips.chip
                radius: 5
                color: Qt.rgba(0.08, 0.075, 0.07, 0.85)
                border.width: 1
                border.color: Qt.rgba(1, 1, 1, 0.35)
                Accessible.role: Accessible.Graphic
                Accessible.name: side === null
                    ? qsTrId("scan.a11y.chipEmpty").arg(index + 1)
                    : qsTrId("scan.a11y.chipRead").arg(index + 1).arg("").trim()

                Grid {
                    anchors.centerIn: parent
                    visible: place.side !== null
                    columns: DirectScan.size
                    spacing: 2
                    Repeater {
                        model: DirectScan.size * DirectScan.size
                        delegate: Rectangle {
                            required property int index
                            width: (chips.chip - 10 - (DirectScan.size - 1) * 2) / DirectScan.size
                            height: width
                            radius: 2
                            color: place.side !== null ? (place.side.colors[index] ?? "transparent")
                                                       : "transparent"
                        }
                    }
                }
                // The side being held, filling towards counting.
                Rectangle {
                    visible: place.index === DirectScan.sides.length && DirectScan.captureProgress > 0
                    x: 4; y: parent.height - 4 - height
                    height: 5; radius: 2.5
                    width: (parent.width - 8) * DirectScan.captureProgress
                    color: "#3FE05A"
                }
            }
        }
    }

    component DoneButton: AppButton {
        objectName: "check.iveDoneIt"
        height: Math.max(52, implicitHeight)
        variant: "secondary"
        leadingIcon: "check"
        text: qsTrId("learn.lesson.iveDoneIt")
    }
    component BackButton: AppButton {
        objectName: "check.back"
        height: Math.max(52, implicitHeight)
        variant: "secondary"
        leadingIcon: "chevron-left"
        text: qsTrId("learn.check.back")
    }

    // Under the camera where it has the screen: the sides, and the two ways out.
    Rectangle {
        id: sheet
        visible: root.takeover
        anchors.bottom: parent.bottom
        width: parent.width
        height: root.takeover ? sheetColumn.height + 2 * Theme.space3 : 0
        color: Theme.paper

        Column {
            id: sheetColumn
            x: Theme.space4; y: Theme.space3
            width: parent.width - 2 * Theme.space4
            spacing: Theme.space2

            Text {
                objectName: root.takeover ? "check.sides" : ""
                width: parent.width
                horizontalAlignment: Text.AlignHCenter
                text: root.sidesWords
                wrapMode: Text.WordWrap
                color: Theme.ink
                font.family: Theme.fontHeading; font.weight: Font.Bold; font.pixelSize: Theme.px(14)
            }
            Chips {
                anchors.horizontalCenter: parent.horizontalCenter
                chip: Math.min(44, (parent.width - 5 * spacing) / 6)
            }
            Loader {
                width: parent.width
                active: root.takeover
                sourceComponent: DoneButton { onClicked: root.iveDoneIt() }
            }
            Loader {
                width: parent.width
                active: root.takeover
                sourceComponent: BackButton { onClicked: root.back() }
            }
        }
    }

    // Wide: the sides read so far, on the camera.
    Chips {
        visible: !root.takeover
        chip: Math.min(48, (camera.width - 2 * Theme.space3 - 5 * spacing) / 6)
        x: Math.round((camera.width - width) / 2)
        y: camera.height - height - Theme.space3
    }

    // Wide: what to do, and what the lesson makes.
    Item {
        id: pane
        visible: !root.takeover
        x: root.beside ? camera.width : 0
        y: root.beside ? 0 : camera.height
        width: root.width - x
        height: root.height - y

        Column {
            id: head
            x: Theme.space4; y: Theme.space4
            width: parent.width - 2 * Theme.space4
            spacing: Theme.space2

            Text {
                width: parent.width
                text: root.title
                wrapMode: Text.WordWrap
                color: Theme.ink
                font.family: Theme.fontHeading; font.weight: Font.ExtraBold; font.pixelSize: Theme.px(24)
                Accessible.role: Accessible.Heading
                Accessible.name: text
            }
            Text {
                objectName: root.takeover ? "" : "check.guidance"
                width: parent.width
                text: CheckWords.looking
                wrapMode: Text.WordWrap
                color: Theme.ink
                font.family: Theme.fontHeading; font.weight: Font.Bold; font.pixelSize: Theme.px(18)
            }
            Text {
                visible: root.roomForTip
                width: parent.width
                text: qsTrId("learn.check.looking.tip")
                wrapMode: Text.WordWrap
                color: Theme.inkMuted(0.7)
                font.family: Theme.fontHeading; font.pixelSize: Theme.px(15)
            }
            Text {
                objectName: root.takeover ? "" : "check.sides"
                width: parent.width
                text: root.sidesWords
                wrapMode: Text.WordWrap
                color: Theme.ink
                font.family: Theme.fontHeading; font.weight: Font.Bold; font.pixelSize: Theme.px(14)
            }
        }

        Item {
            anchors.top: head.bottom; anchors.topMargin: Theme.space2
            anchors.bottom: foot.top; anchors.bottomMargin: Theme.space2
            x: Theme.space4
            width: parent.width - 2 * Theme.space4

            // Left out where there is no room for it to be worth seeing.
            visible: height >= 90

            Loader {
                id: goal
                active: !root.takeover
                width: Math.max(0, Math.min(parent.width, parent.height - caption.height - Theme.space1, 360))
                height: width
                anchors.horizontalCenter: parent.horizontalCenter
                y: Math.max(0, (parent.height - height - caption.height - Theme.space1) / 2)
                sourceComponent: GoalCube {
                    cubeName: "check.goal"
                    lesson: LessonCheck.lesson
                }
            }
            Text {
                id: caption
                anchors.top: goal.bottom; anchors.topMargin: Theme.space1
                width: parent.width
                horizontalAlignment: Text.AlignHCenter
                text: goal.item ? goal.item.viewWords : ""
                wrapMode: Text.WordWrap
                font.family: Theme.fontHeading; font.pixelSize: Theme.px(13)
                color: Theme.inkMuted(0.65)
                Accessible.ignored: true
            }
        }

        Column {
            id: foot
            anchors.bottom: parent.bottom; anchors.bottomMargin: Theme.space3
            x: Theme.space4
            width: parent.width - 2 * Theme.space4
            spacing: Theme.space2

            Loader {
                width: parent.width
                active: !root.takeover
                sourceComponent: DoneButton { onClicked: root.iveDoneIt() }
            }
            Loader {
                width: parent.width
                active: !root.takeover
                sourceComponent: BackButton { onClicked: root.back() }
            }
        }
    }
}
