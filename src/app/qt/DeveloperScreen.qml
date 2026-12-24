// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
import QtQuick
import Cubeulator

// Developer (docs/design/screens/developer.md): the switch that starts the Tracy
// profiler, now and with the app, where to connect to it, and the switch that
// has the next start wait for a connection (docs/profiling.md).
//
// Under About, which lists it once the version has been pressed five times, and
// always in a build that profiles by default. A build with no Tracy client says
// so here, rather than leave a person wondering where the switches are.
Rectangle {
    id: root
    color: Theme.paper

    function goBack() {
        AppState.closeDeveloper();
    }

    // Hands are on the keys: back leaves.
    focus: true
    Component.onCompleted: forceActiveFocus()
    Keys.onEscapePressed: root.goBack()
    Keys.onBackPressed: root.goBack()
    // Entering the screen says what it is.
    Accessible.role: Accessible.Pane
    Accessible.name: qsTrId("developer.title")

    readonly property string profilerLine: {
        switch (ProfilerSwitch.status) {
        case "connected":
            return qsTrId("developer.profiler.connected");
        case "listening":
            return ProfilerSwitch.address === "" ? qsTrId("developer.profiler.offline")
                                                 : qsTrId("developer.profiler.listening").arg(ProfilerSwitch.address);
        case "stopping":
            return qsTrId("developer.profiler.stopping");
        default:
            return ProfilerSwitch.onNetwork ? qsTrId("developer.profiler.note.network")
                                            : qsTrId("developer.profiler.note.local");
        }
    }

    // Tracy says nothing when it connects, and a phone changes network.
    Timer {
        interval: 1000
        repeat: true
        running: true
        triggeredOnStart: true
        onTriggered: ProfilerSwitch.refresh()
    }

    component Note: Text {
        width: parent ? parent.width : implicitWidth
        wrapMode: Text.Wrap
        font.family: Theme.fontHeading; font.pixelSize: Theme.px(13)
        color: Theme.inkMuted(0.7)
        // The address is no use to a person who cannot hear it.
        Accessible.role: Accessible.StaticText
        Accessible.name: text
    }

    Item {
        width: Math.min(root.width, 640)
        height: parent.height
        anchors.horizontalCenter: parent.horizontalCenter

        // Top bar: back and the title, as on About.
        Item {
            id: bar
            width: parent.width
            height: Math.max(64, titleText.implicitHeight + 2 * Theme.space3)

            AppButton {
                id: back
                objectName: "developer.back"
                anchors.left: parent.left; anchors.leftMargin: Theme.space3
                anchors.verticalCenter: parent.verticalCenter
                variant: "ghost"; leadingIcon: "chevron-left"
                text: qsTrId("common.back")
                onClicked: root.goBack()
            }
            Text {
                id: titleText
                objectName: "developer.title"
                anchors.left: back.right; anchors.leftMargin: Theme.space2
                anchors.right: parent.right; anchors.rightMargin: Theme.space3
                anchors.verticalCenter: parent.verticalCenter
                text: qsTrId("developer.title")
                wrapMode: Text.Wrap
                font.family: Theme.fontHeading; font.weight: Font.ExtraBold; font.pixelSize: Theme.px(22)
                color: Theme.ink
                Accessible.role: Accessible.Heading
                Accessible.name: text
            }
            Rectangle { anchors.bottom: parent.bottom; width: parent.width; height: 2; color: Theme.divider }
        }

        Flickable {
            id: scroller
            objectName: "developer.scroll"
            anchors.top: bar.bottom; anchors.bottom: parent.bottom
            width: parent.width
            clip: true
            boundsBehavior: Flickable.StopAtBounds
            contentWidth: width
            contentHeight: body.height + Theme.space6 * 2

            Column {
                id: body
                x: Theme.space6; y: Theme.space6
                width: scroller.width - Theme.space6 * 2
                spacing: Theme.space6

                Column {
                    visible: ProfilerSwitch.available
                    width: parent.width
                    spacing: Theme.space2
                    Toggle {
                        objectName: "developer.profiler"
                        checked: ProfilerSwitch.enabled
                        label: qsTrId("developer.profiler")
                        onToggled: ProfilerSwitch.enabled = !ProfilerSwitch.enabled
                    }
                    // What it is for while it is off, and then what it is doing.
                    Note {
                        objectName: "developer.profilerStatus"
                        text: root.profilerLine
                        color: ProfilerSwitch.status === "stopping" ? Theme.warning : Theme.inkMuted(0.7)
                    }
                }

                // Tracy records nothing before it connects, so this is how a
                // whole start is recorded where there is no command line.
                Column {
                    visible: ProfilerSwitch.available
                    width: parent.width
                    spacing: Theme.space2
                    Toggle {
                        objectName: "developer.wait"
                        checked: ProfilerSwitch.waitNextLaunch
                        label: qsTrId("developer.wait")
                        onToggled: ProfilerSwitch.waitNextLaunch = !ProfilerSwitch.waitNextLaunch
                    }
                    Note {
                        objectName: "developer.waitNote"
                        text: qsTrId("developer.wait.note").arg(ProfilerSwitch.waitSeconds)
                    }
                }

                Note {
                    objectName: "developer.none"
                    visible: !ProfilerSwitch.available
                    text: qsTrId("developer.none")
                }
            }
        }
    }
}
