// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
import QtQuick
import Cubeulator

Rectangle {
    id: root
    color: Theme.paper
    readonly property bool wide: width >= Theme.wideBreakpoint

    // Entering the screen says what it is; Tab then starts at its first button.
    focus: true
    Component.onCompleted: forceActiveFocus()
    Accessible.role: Accessible.Pane
    Accessible.name: qsTrId("app.name")

    // The cube is made once the menu has been drawn, not before: the first
    // frame of a 3D view is the longest the GUI thread is held at start-up
    // (docs/performance.md, "Screens"), and the person waits for the buttons,
    // not for the cube.
    property bool menuDrawn: false
    Connections {
        target: root.Window.window
        enabled: !root.menuDrawn
        function onFrameSwapped() { root.menuDrawn = true; }
    }

    // ---- narrow (phone) ----
    Column {
        visible: !root.wide
        anchors.fill: parent
        anchors.margins: Theme.space6
        spacing: Theme.space4

        Text {
            text: qsTrId("app.name")
            font.capitalization: Font.AllUppercase
            color: Theme.accent
            font.family: Theme.fontHeading
            font.pixelSize: 11
            font.letterSpacing: 1.6
            Accessible.role: Accessible.Heading
            Accessible.name: text
        }

        Item {
            id: cubeRoom
            width: parent.width
            // What the name and the buttons under it leave.
            height: root.height - 412
            // Only the layout that is on show has a cube: the other was built
            // and never drawn, and a cube costs more to make than the rest of
            // the screen put together.
            Loader {
                active: root.menuDrawn && !root.wide
                anchors.centerIn: parent
                sourceComponent: Cube3DView {
                    // Smaller where the window is short, so that it does not
                    // sit over the buttons.
                    width: Math.min(190, cubeRoom.height); height: width
                    shaderStyle: SettingsState.shaderStyleIndex
                    autoRotate: SettingsState.cubeAutoRotate
                    autoRotateSpeed: SettingsState.rotateSpeedValue
                    showStats: SettingsState.statsForNerds && !root.wide
                    LayoutMirroring.enabled: false
                    LayoutMirroring.childrenInherit: true
                }
            }
        }

        Column {
            width: parent.width
            spacing: Theme.space2

            AppButton {
                width: parent.width; height: 46
                variant: "primary"; block: true
                objectName: "launch.startScan"; text: qsTrId("home.scan"); trailingIcon: "chevron-right"
                onClicked: AppState.beginScan()
            }
            AppButton {
                width: parent.width; height: 44
                variant: "secondary"; block: true
                objectName: "launch.learn"; text: qsTrId("learn.home"); trailingIcon: "chevron-right"
                onClicked: AppState.openLearn()
            }
            AppButton {
                width: parent.width; height: 44
                variant: "secondary"; block: true
                objectName: "launch.other"; text: qsTrId("home.other"); trailingIcon: "chevron-right"
                onClicked: AppState.openEntry()
            }
            AppButton {
                width: parent.width; height: 44
                variant: "secondary"; block: true
                objectName: "launch.solveHistory"; text: qsTrId("home.history"); trailingIcon: "chevron-right"
                onClicked: AppState.openHistory()
            }
            Rectangle { width: parent.width; height: 1; color: Theme.divider }
            Item {
                width: parent.width
                height: 40
                AppButton {
                    anchors.left: parent.left
                    anchors.verticalCenter: parent.verticalCenter
                    objectName: "launch.language"; variant: "ghost"; text: LanguageManager.currentLanguageName; leadingIcon: "globe"
                    onClicked: AppState.openSettings()
                }
                AppButton {
                    anchors.right: parent.right
                    anchors.verticalCenter: parent.verticalCenter
                    objectName: "launch.settings"; variant: "ghost"; text: qsTrId("common.settings"); leadingIcon: "menu"
                    onClicked: AppState.openSettings()
                }
            }
        }
    }

    // ---- wide (tablet/desktop) ----
    Row {
        visible: root.wide
        anchors.fill: parent

        // An Item with explicit anchors, not a Column with a hand-computed
        // spacer: the previous fixed "parent.height - 340" spacer assumed a
        // specific window height and pushed the English/Settings footer
        // below the visible area on shorter windows. Anchoring the footer to
        // the bottom and the hero copy to vertical-center keeps every piece
        // on screen at any wide-layout height.
        Item {
            id: leftPane
            width: parent.width / 2
            height: parent.height

            readonly property real pad: Theme.space8 + Theme.space2

            Text {
                id: appName
                anchors.top: parent.top
                anchors.left: parent.left
                anchors.margins: leftPane.pad
                text: qsTrId("app.name")
                font.capitalization: Font.AllUppercase
                color: Theme.accent
                font.family: Theme.fontHeading
                font.pixelSize: 11
                font.letterSpacing: 1.8
            }

            Column {
                anchors.left: parent.left
                anchors.right: parent.right
                anchors.leftMargin: leftPane.pad
                anchors.rightMargin: leftPane.pad
                // Centred, as long as it has room to be: a longer translation (or a wider
                // face) makes it taller than the pane's middle has room for, and a column
                // that grows evenly up and down then sets its last row of buttons over the
                // footer's. It is moved off the middle only as far as keeps it between the
                // product name and the footer.
                anchors.verticalCenter: parent.verticalCenter
                readonly property real centred: leftPane.height / 2 - height / 2
                anchors.verticalCenterOffset:
                    Math.max(appName.y + appName.height + Theme.space2,
                             Math.min(centred, footer.y - Theme.space2 - height)) - centred
                spacing: Theme.space3
                Text {
                    text: qsTrId("app.tagline")
                    color: Theme.ink
                    font.family: Theme.fontHeading
                    font.weight: Font.ExtraBold
                    font.pixelSize: 44
                    lineHeight: 0.98
                    lineHeightMode: Text.ProportionalHeight
                    // The line break is the author's; a longer line is not cut
                    // off or run into the other pane, it wraps.
                    width: parent.width
                    wrapMode: Text.WordWrap
                    Accessible.role: Accessible.Heading
                    Accessible.name: text
                }
                Text {
                    text: qsTrId("home.lede")
                    color: Theme.inkMuted(0.55)
                    font.family: Theme.fontHeading
                    font.pixelSize: 15
                    // 340 where the pane has it; an iPad mini held upright does not.
                    width: Math.min(340, parent.width)
                    wrapMode: Text.WordWrap
                }
                Flow {
                    width: parent.width
                    spacing: Theme.space3
                    topPadding: Theme.space3
                    AppButton {
                        height: 46; variant: "primary"
                        objectName: "launch.startScan"; text: qsTrId("home.scan"); trailingIcon: "chevron-right"
                        onClicked: AppState.beginScan()
                    }
                    AppButton { objectName: "launch.learn"; height: 46; variant: "secondary"; text: qsTrId("learn.home"); onClicked: AppState.openLearn() }
                    AppButton { objectName: "launch.other"; height: 46; variant: "secondary"; text: qsTrId("home.other"); onClicked: AppState.openEntry() }
                    AppButton { objectName: "launch.solveHistory"; height: 46; variant: "secondary"; text: qsTrId("home.history"); onClicked: AppState.openHistory() }
                }
            }

            Row {
                id: footer
                anchors.left: parent.left
                anchors.bottom: parent.bottom
                anchors.margins: leftPane.pad
                spacing: Theme.space6
                AppButton { objectName: "launch.language"; variant: "ghost"; text: LanguageManager.currentLanguageName; leadingIcon: "globe"; onClicked: AppState.openSettings() }
                AppButton { objectName: "launch.settings"; variant: "ghost"; text: qsTrId("common.settings"); leadingIcon: "menu"; onClicked: AppState.openSettings() }
            }
        }

        Rectangle {
            width: parent.width / 2
            height: parent.height
            color: Theme.surface

            Rectangle { anchors.left: parent.left; width: 2; height: parent.height; color: Theme.divider }

            Loader {
                active: root.menuDrawn && root.wide
                anchors.centerIn: parent
                sourceComponent: Cube3DView {
                    width: 320; height: 320
                    shaderStyle: SettingsState.shaderStyleIndex
                    autoRotate: SettingsState.cubeAutoRotate
                    autoRotateSpeed: SettingsState.rotateSpeedValue
                    showStats: SettingsState.statsForNerds && root.wide
                    LayoutMirroring.enabled: false
                    LayoutMirroring.childrenInherit: true
                }
            }
        }
    }
}
