// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
import QtQuick
import Cubeulator

// Help reading the learner's cube: the camera, what to do next, and the sides
// read so far. There is always the cube on screen to go to instead.
//
// Narrow, the camera takes over, with the words under it. Wide (`beside`), it
// sits beside them.
Item {
    id: root

    property bool beside: false

    // A colour as the scanner names it ("white") as a word in a sentence.
    function colourWord(name) {
        return HelpWords.colour(name.charAt(0).toUpperCase() + name.slice(1));
    }

    readonly property bool failed: DirectScan.cameraError !== ""
    readonly property string guidance: {
        if (failed)
            return qsTrId("learn.help.scan.failed");
        if (!DirectScan.running || DirectScan.settingUp)
            return qsTrId("learn.help.scan.starting");
        if (DirectScan.ambiguous) {
            const corner = DirectScan.settlingCorner;
            return corner.length === 3
                ? qsTrId("learn.help.scan.corner").arg(colourWord(corner[0]))
                      .arg(colourWord(corner[1])).arg(colourWord(corner[2]))
                : qsTrId("learn.help.scan.twoSides");
        }
        if (DirectScan.conflicted)
            return qsTrId("learn.help.scan.again");
        if (DirectScan.reading || camera.cubeInView)
            return qsTrId("learn.help.scan.still");
        return DirectScan.sidesRead === 0 ? qsTrId("learn.help.scan.first")
                                          : qsTrId("learn.help.scan.next");
    }
    readonly property string title: qsTrId("learn.help.scan.title")
    // For the panel to say to a screen reader.
    readonly property string spoken: guidance

    HelpCamera {
        id: camera
        x: root.beside ? sheet.width : 0
        width: root.width - x
        height: root.beside ? root.height : root.height - sheet.height
    }

    Flickable {
        id: sheet
        objectName: "help.scanSheet"
        width: root.beside ? Math.round(Math.min(440, Math.max(280, root.width * 0.44))) : root.width
        // Under the camera it is as tall as its words, and never more than
        // leaves the camera most of the screen.
        height: root.beside ? root.height
                            : Math.min(column.height + 2 * Theme.space3, Math.round(root.height * 0.6))
        y: root.beside ? 0 : root.height - height
        contentWidth: width
        contentHeight: column.height + 2 * Theme.space3
        clip: true
        boundsBehavior: Flickable.StopAtBounds

        Column {
            id: column
            width: Math.min(480, sheet.width - 2 * Theme.space4)
            x: Math.round((sheet.width - width) / 2)
            y: root.beside ? Math.max(Theme.space3, Math.round((sheet.height - height) / 2))
                           : Theme.space3
            spacing: Theme.space3

            Text {
                objectName: "help.heading"
                width: parent.width
                text: root.title
                wrapMode: Text.WordWrap
                font.family: Theme.fontHeading; font.weight: Font.ExtraBold; font.pixelSize: Theme.px(22)
                color: Theme.ink
                Accessible.role: Accessible.Heading
                Accessible.name: text
            }
            Text {
                objectName: "help.guidance"
                width: parent.width
                text: root.guidance
                wrapMode: Text.WordWrap
                lineHeight: 1.15
                font.family: Theme.fontHeading; font.pixelSize: Theme.px(17)
                color: Theme.ink
            }
            Text {
                objectName: "help.sides"
                visible: !root.failed
                width: parent.width
                text: qsTrId("learn.help.scan.count").arg(HelpWords.digits(DirectScan.sidesRead))
                wrapMode: Text.WordWrap
                font.family: Theme.fontHeading; font.pixelSize: Theme.px(14)
                color: Theme.inkMuted(0.75)
            }

            // The sides read so far, each as the camera saw it, in six places.
            Row {
                id: chips
                visible: !root.failed
                readonly property real chip: Math.min(44, Math.floor((parent.width - 5 * spacing) / 6))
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
                        color: "#141312"
                        border.width: 1
                        border.color: Theme.outline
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
                                    color: place.side !== null
                                        ? (place.side.colors[index] ?? "transparent") : "transparent"
                                }
                            }
                        }
                        // The side being held, filling towards counting.
                        Rectangle {
                            visible: place.index === DirectScan.sides.length
                                     && DirectScan.captureProgress > 0
                            x: 4; y: parent.height - 4 - height
                            height: 5; radius: 2.5
                            width: (parent.width - 8) * DirectScan.captureProgress
                            color: "#3FE05A"
                        }
                    }
                }
            }

            AppButton {
                objectName: "help.tryAgain"
                visible: root.failed
                width: parent.width; height: Math.max(52, implicitHeight)
                leadingIcon: "refresh"
                text: qsTrId("common.tryAgain")
                onClicked: AppState.useLessonCamera("scan")
            }
            AppButton {
                objectName: "help.screen"
                width: parent.width; height: Math.max(48, implicitHeight)
                variant: root.failed ? "secondary" : "ghost"
                text: qsTrId("learn.help.need.screen")
                onClicked: LessonHelp.useScreenCube()
            }
        }
    }
}
