// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
import QtQuick
import Cubeulator

Rectangle {
    id: root
    color: Theme.paper
    readonly property bool wide: width >= Theme.wideBreakpoint

    component SectionLabel: Text {
        font.family: Theme.fontHeading
        font.pixelSize: Theme.px(11)
        font.letterSpacing: 1.4
        // Small-capital labels are written in sentence case in the catalogue
        // and capitalised here, which is locale-aware (content.md).
        font.capitalization: Font.AllUppercase
        color: Theme.accentOnPage
        Accessible.role: Accessible.Heading
        Accessible.name: text
    }

    // settings.confirm-clear: the same question History asks.
    property bool confirmingClear: false

    // Entering the screen says what it is, and Esc is Back.
    focus: true
    Component.onCompleted: forceActiveFocus()
    Keys.onEscapePressed: AppState.closeSettings()
    Keys.onBackPressed: AppState.closeSettings()
    Accessible.role: Accessible.Pane
    Accessible.name: qsTrId("common.settings")

    // The theme choices by their key, so that each is a plain qsTrId() call
    // the extractor can see; SettingsState owns the keys, not the words.
    readonly property var themeLabels: ({
        system: qsTrId("settings.theme.system"),
        light: qsTrId("settings.theme.light"),
        dark: qsTrId("settings.theme.dark")
    })

    component ChipRow: Flow {
        id: chipRoot
        property var options: []
        property int currentIndex: 0
        // What a screen reader calls the set of choices: the section's label.
        property string groupName: ""
        signal selected(int index)
        width: parent ? parent.width : 0
        spacing: Theme.space2

        Accessible.role: Accessible.Grouping
        Accessible.name: chipRoot.groupName

        Repeater {
            model: chipRoot.options
            delegate: AppButton {
                objectName: chipRoot.objectName !== "" ? chipRoot.objectName + "." + index : ""
                // No wider than the row: "Same as this device (Deutsch)" is
                // longer than a phone's, and a longer language's is longer
                // still; it wraps rather than running off the window.
                maxWidth: chipRoot.width
                text: modelData
                variant: index === chipRoot.currentIndex ? "primary" : "secondary"
                checkable: true
                checked: index === chipRoot.currentIndex
                onClicked: chipRoot.selected(index)
            }
        }
    }

    // A switch: a check box and its label. Tab reaches it, Space and Enter turn
    // it, and a screen reader says what it is, whether it is on, and turns it.
    // The whole line takes the press, and is 44 points high at least: the box
    // alone is too small a thing to hit.
    component Toggle: Item {
        id: toggleRoot
        property bool checked: false
        property string label: ""
        signal toggled()
        width: parent ? parent.width : implicitWidth
        implicitWidth: toggleBox.width + Theme.space2 + toggleLabel.implicitWidth
        implicitHeight: Math.max(44, toggleLabel.height)

        activeFocusOnTab: true
        Accessible.role: Accessible.CheckBox
        Accessible.name: toggleRoot.label
        Accessible.focusable: true
        Accessible.checkable: true
        Accessible.checked: toggleRoot.checked
        Accessible.onToggleAction: toggleRoot.toggled()
        Accessible.onPressAction: toggleRoot.toggled()
        Keys.onPressed: (event) => {
            if (event.key === Qt.Key_Space || event.key === Qt.Key_Return || event.key === Qt.Key_Enter) {
                event.accepted = true;
                if (!event.isAutoRepeat)
                    toggleRoot.toggled();
            }
        }

        Rectangle {
            id: toggleBox
            width: 20; height: 20
            anchors.left: parent.left; anchors.verticalCenter: parent.verticalCenter
            color: "transparent"
            border.width: 1.5; border.color: Theme.divider
            Icon { anchors.centerIn: parent; visible: toggleRoot.checked; name: "check"; color: Theme.accent; width: 14; height: 14; strokeWidth: 3 }
            // The ring goes round the box, on its edge: the row has no room of
            // its own, and the list it is in clips what is outside it.
            FocusRing { active: toggleRoot.activeFocus }
        }
        Text {
            id: toggleLabel
            text: toggleRoot.label
            anchors.left: toggleBox.right; anchors.leftMargin: Theme.space2
            anchors.verticalCenter: parent.verticalCenter
            width: Math.min(implicitWidth, toggleRoot.width - toggleBox.width - Theme.space2)
            wrapMode: Text.Wrap
            font.family: Theme.fontHeading; font.pixelSize: Theme.px(13); color: Theme.ink
            Accessible.ignored: true
        }
        MouseArea { anchors.fill: parent; cursorShape: Qt.PointingHandCursor; onClicked: toggleRoot.toggled() }
    }

    component SettingsBody: Column {
        spacing: Theme.space6
        width: parent ? parent.width : 0

        Column {
            width: parent.width
            spacing: Theme.space2
            SectionLabel { text: qsTrId("settings.section.camera") }

            // Desktop: pick from whatever's actually plugged in.
            // CameraController (not CameraDeviceModel) is the source of
            // truth here: it's the same controller DirectScan.start() reads
            // selectedDeviceId from, and its refreshDevices() runs off the
            // GUI thread (see camera_controller.hpp) - CameraDeviceModel's
            // refresh() enumerated synchronously and would freeze the window
            // for the several seconds real hardware enumeration takes.
            Column {
                visible: !AppState.isMobile
                width: parent.width
                spacing: Theme.space2
                Text {
                    text: CameraController.busy
                        ? qsTrId("settings.camera.finding")
                        : CameraController.devices.length > 0
                            ? qsTrId("settings.camera.choose")
                            : qsTrId("settings.camera.none")
                    font.family: Theme.fontHeading; font.pixelSize: Theme.px(12)
                    color: Theme.inkMuted(0.6)
                    width: parent.width; wrapMode: Text.WordWrap
                }
                ChipRow {
                    visible: CameraController.devices.length > 0
                    objectName: "settings.camera"
                    groupName: qsTrId("settings.section.camera")
                    options: CameraController.devices.map(function (d) { return d.label; })
                    currentIndex: CameraController.devices.findIndex(function (d) { return d.id === CameraController.selectedDeviceId; })
                    onSelected: (index) => CameraController.selectDevice(CameraController.devices[index].id)
                }
                AppButton {
                    variant: "ghost"; objectName: "settings.refreshCameras"; leadingIcon: "refresh"; text: qsTrId("common.lookAgain")
                    onClicked: CameraController.refreshDevices()
                }
            }

            // Mobile: one camera, so this is about permission, not choice.
            Column {
                visible: AppState.isMobile
                width: parent.width
                spacing: Theme.space2
                Row {
                    spacing: Theme.space2
                    Icon {
                        anchors.verticalCenter: parent.verticalCenter
                        name: AppState.cameraGranted ? "check" : "alert-triangle"
                        color: AppState.cameraGranted ? Theme.detected : Theme.warning
                        width: 16; height: 16; strokeWidth: 2.4
                    }
                    Text {
                        anchors.verticalCenter: parent.verticalCenter
                        text: AppState.cameraGranted ? qsTrId("settings.camera.allowed") : qsTrId("settings.camera.refused")
                        font.family: Theme.fontHeading; font.pixelSize: Theme.px(13); color: Theme.ink
                    }
                }
                AppButton {
                    visible: !AppState.cameraGranted
                    objectName: "settings.grantCamera"; variant: "secondary"; text: qsTrId("permission.allow")
                    onClicked: AppState.requestPermission()
                }
            }
        }

        Column {
            width: parent.width
            spacing: Theme.space2
            SectionLabel { text: qsTrId("settings.section.solving") }
            // The way the next cube is solved. The solve screen has the same
            // row, which also carries on from the cube in hand.
            SolveMethodPicker {
                objectName: "settings.method"
                groupName: qsTrId("settings.section.solving")
                current: SettingsState.solveMethod
                onSelected: (method) => SettingsState.solveMethod = method
            }
        }

        Column {
            width: parent.width
            spacing: Theme.space2
            SectionLabel { text: qsTrId("settings.section.appearance") }
            ChipRow {
                objectName: "settings.theme"
                groupName: qsTrId("settings.section.appearance")
                options: SettingsState.themeModes.map(function (m) { return root.themeLabels[m.key]; })
                currentIndex: SettingsState.themeModes.findIndex(function (m) { return m.key === SettingsState.themeMode; })
                onSelected: (index) => SettingsState.themeMode = SettingsState.themeModes[index].key
            }
            // How much the screens move by themselves: as the device asks, less, or
            // as before. Applies at once, and says so by doing it.
            Text {
                text: qsTrId("settings.motion")
                font.family: Theme.fontHeading; font.pixelSize: Theme.px(12)
                color: Theme.inkMuted(0.6)
                width: parent.width; wrapMode: Text.WordWrap
                topPadding: Theme.space2
            }
            ChipRow {
                objectName: "settings.motion"
                groupName: qsTrId("settings.motion")
                options: [qsTrId("settings.motion.system"), qsTrId("settings.motion.reduced"), qsTrId("settings.motion.full")]
                currentIndex: Math.max(0, SettingsState.motionModes.indexOf(SettingsState.motion))
                onSelected: (index) => SettingsState.motion = SettingsState.motionModes[index]
            }
        }

        Column {
            width: parent.width
            spacing: Theme.space2
            SectionLabel { text: qsTrId("settings.section.language") }
            // The first choice follows the device; the rest are the nine
            // languages, each written in itself and never translated. Choosing
            // one applies at once - strings, direction, numbers - and is kept
            // under language/code (LanguageManager).
            ChipRow {
                objectName: "settings.language"
                groupName: qsTrId("settings.section.language")
                readonly property var languages: LanguageManager.availableLanguages()
                options: [qsTrId("settings.language.system").arg(LanguageManager.deviceLanguage().name)]
                    .concat(languages.map(function (l) { return l.name; }))
                currentIndex: {
                    if (LanguageManager.selectedLanguage === "")
                        return 0;
                    for (var i = 0; i < languages.length; ++i) {
                        if (languages[i].code === LanguageManager.selectedLanguage)
                            return i + 1;
                    }
                    return 0;
                }
                onSelected: (index) => {
                    if (index === 0)
                        LanguageManager.useSystemLanguage();
                    else
                        LanguageManager.setLanguage(languages[index - 1].code);
                }
            }
        }

        // Solves kept on this device (history.md). Off stops adding; it does
        // not delete - Clear history does, after asking.
        Column {
            width: parent.width
            spacing: Theme.space2
            SectionLabel { text: qsTrId("settings.section.history") }
            Toggle {
                objectName: "settings.keepHistory"
                checked: SolveHistory.keep
                label: qsTrId("settings.history.keep")
                onToggled: SolveHistory.keep = !SolveHistory.keep
            }
            Text {
                text: qsTrId("settings.history.note")
                font.family: Theme.fontHeading; font.pixelSize: Theme.px(12)
                color: Theme.inkMuted(0.6)
                width: parent.width; wrapMode: Text.WordWrap
            }
            AppButton {
                objectName: "settings.clearHistory"
                variant: "secondary"
                maxWidth: parent.width
                text: qsTrId("history.clear")
                enabled: SolveHistory.count > 0
                onClicked: root.confirmingClear = true
            }
        }

        Column {
            width: parent.width
            spacing: Theme.space2
            SectionLabel { text: qsTrId("settings.dev.cubeStyle") }
            Text {
                text: qsTrId("settings.dev.cubeStyle.note")
                font.family: Theme.fontHeading; font.pixelSize: Theme.px(12)
                color: Theme.inkMuted(0.6)
                width: parent.width; wrapMode: Text.WordWrap
            }
            ChipRow {
                objectName: "settings.cubeStyle"
                groupName: qsTrId("settings.dev.cubeStyle")
                options: SettingsState.shaderStyles
                currentIndex: SettingsState.shaderStyleIndex
                onSelected: (index) => SettingsState.shaderStyleIndex = index
            }
        }

        Column {
            width: parent.width
            spacing: Theme.space3
            SectionLabel { text: qsTrId("settings.dev.motion") }
            Toggle {
                objectName: "settings.cubeAutoRotate"
                checked: SettingsState.cubeAutoRotate
                label: qsTrId("settings.dev.autoRotate")
                onToggled: SettingsState.cubeAutoRotate = !SettingsState.cubeAutoRotate
            }
            ChipRow {
                objectName: "settings.rotateSpeed"
                groupName: qsTrId("settings.dev.motion")
                options: SettingsState.rotateSpeeds
                currentIndex: SettingsState.rotateSpeedIndex
                onSelected: (index) => SettingsState.rotateSpeedIndex = index
                // Off with Auto-rotate. Each chip draws itself in the switched-off style
                // when it is disabled (AppButton.qml), and a row that faded them as well
                // made a label nobody could read, so the row does not
                // (tests/system/settings_test.cpp holds it).
                enabled: SettingsState.cubeAutoRotate
            }
        }

        Column {
            width: parent.width
            spacing: Theme.space2
            SectionLabel { text: qsTrId("settings.dev.rendering") }
            readonly property string currentBackendName: SettingsState.graphicsApiNames[GraphicsInfo.api] || ("API " + GraphicsInfo.api)
            readonly property bool pendingRestart: SettingsState.graphicsBackend !== "auto"
                && SettingsState.graphicsBackendKeyNames[SettingsState.graphicsBackend] !== currentBackendName
            Text {
                text: qsTrId("settings.dev.backend").arg(parent.currentBackendName)
                font.family: Theme.fontHeading; font.pixelSize: Theme.px(12)
                color: Theme.inkMuted(0.6)
                width: parent.width; wrapMode: Text.WordWrap
            }
            ChipRow {
                objectName: "settings.graphicsBackend"
                groupName: qsTrId("settings.dev.rendering")
                options: SettingsState.availableGraphicsBackends.map(function (b) { return b.label; })
                currentIndex: SettingsState.availableGraphicsBackends.findIndex(function (b) { return b.key === SettingsState.graphicsBackend; })
                onSelected: (index) => SettingsState.graphicsBackend = SettingsState.availableGraphicsBackends[index].key
            }
            Text {
                visible: parent.pendingRestart
                text: qsTrId("settings.dev.restart")
                font.family: Theme.fontHeading; font.pixelSize: Theme.px(12)
                color: Theme.warning
                width: parent.width; wrapMode: Text.WordWrap
            }
        }

        // The way to About on every platform (platforms.md): the only way on
        // Windows, Linux and a phone, which have no application menu, and an
        // addition to the menu on a Mac. The GPL notices are under it, so a
        // phone has to be able to reach them too.
        Column {
            width: parent.width
            AppButton {
                objectName: "settings.about"
                variant: "ghost"
                text: qsTrId("settings.about")
                onClicked: AppState.openAbout()
            }
        }

        Column {
            width: parent.width
            spacing: Theme.space3
            SectionLabel { text: qsTrId("settings.section.developer") }
            Toggle {
                objectName: "settings.statsForNerds"
                checked: SettingsState.statsForNerds
                label: qsTrId("settings.dev.stats")
                onToggled: SettingsState.statsForNerds = !SettingsState.statsForNerds
            }

            // The diagnostics channel (docs/diagnostics.md): what the scan
            // read and how it was named, written as it happens to a file a
            // person or another program can read. Developer-only, off at every
            // start unless CUBE_DIAGNOSTICS says otherwise, and switched here
            // without a restart. Ctrl+Shift+D and Ctrl+Shift+S do the same
            // from any screen (DesktopShell.qml).
            Toggle {
                objectName: "settings.diagnostics"
                visible: Diagnostics.available
                checked: Diagnostics.enabled
                label: qsTrId("settings.dev.diagnostics")
                onToggled: Diagnostics.enabled = !Diagnostics.enabled
            }
            // A separate switch: frames show whatever the camera sees. It only
            // takes effect while the one above is on.
            Toggle {
                objectName: "settings.diagnosticsFrames"
                visible: Diagnostics.available
                checked: Diagnostics.framesEnabled
                label: qsTrId("settings.dev.diagnosticsFrames")
                onToggled: Diagnostics.framesEnabled = !Diagnostics.framesEnabled
            }
            AppButton {
                objectName: "settings.diagnosticsSnapshot"
                visible: Diagnostics.available
                variant: "secondary"
                text: qsTrId("settings.dev.diagnosticsSnapshot")
                onClicked: Diagnostics.snapshot()
            }
            Text {
                objectName: "settings.diagnosticsPath"
                visible: Diagnostics.available
                text: Diagnostics.enabled ? Diagnostics.path : Diagnostics.directory
                font.family: Theme.fontMono; font.pixelSize: Theme.px(11)
                color: Theme.inkMuted(0.6)
                width: parent.width; wrapMode: Text.WrapAnywhere
            }
            Text {
                objectName: "settings.diagnosticsError"
                visible: Diagnostics.error !== ""
                text: Diagnostics.error
                font.family: Theme.fontHeading; font.pixelSize: Theme.px(12)
                color: Theme.warning
                width: parent.width; wrapMode: Text.WordWrap
            }

            // The Tracy profiler (docs/profiling.md). It can only start with
            // the app, so the switch is for the next start. Not shown in a
            // build that has no profiler, which the store's is.
            Toggle {
                objectName: "settings.profiler"
                visible: ProfilerSwitch.available
                checked: ProfilerSwitch.enabled
                label: qsTrId("settings.dev.profiler")
                onToggled: ProfilerSwitch.enabled = !ProfilerSwitch.enabled
            }
            Text {
                objectName: "settings.profilerAddress"
                visible: ProfilerSwitch.address !== ""
                text: qsTrId("settings.dev.profiler.listening").arg(ProfilerSwitch.address)
                font.family: Theme.fontHeading; font.pixelSize: Theme.px(12)
                color: Theme.inkMuted(0.6)
                width: parent.width; wrapMode: Text.WordWrap
            }
            Text {
                objectName: "settings.profilerRestart"
                visible: ProfilerSwitch.available && ProfilerSwitch.restartNeeded
                text: qsTrId("settings.dev.profiler.restart")
                font.family: Theme.fontHeading; font.pixelSize: Theme.px(12)
                color: Theme.warning
                width: parent.width; wrapMode: Text.WordWrap
            }
        }
    }

    // ---- narrow ----
    Column {
        visible: !root.wide
        anchors.fill: parent
        anchors.margins: Theme.space6
        spacing: Theme.space4

        Row {
            width: parent.width
            spacing: Theme.space2
            AppButton { variant: "ghost"; objectName: "settings.back"; leadingIcon: "chevron-left"; text: qsTrId("common.back"); onClicked: AppState.closeSettings() }
        }
        Text { text: qsTrId("common.settings"); font.family: Theme.fontHeading; font.weight: Font.ExtraBold; font.pixelSize: Theme.px(28); color: Theme.ink; Accessible.role: Accessible.Heading; Accessible.name: text }

        Flickable {
            width: parent.width
            height: root.height - 160
            contentHeight: body.implicitHeight
            clip: true
            SettingsBody { id: body; width: parent.width }
        }
    }

    // ---- wide ----
    Row {
        visible: root.wide
        anchors.fill: parent

        Column {
            width: parent.width / 2
            height: parent.height
            padding: Theme.space8 + Theme.space2
            spacing: Theme.space4

            AppButton { variant: "ghost"; objectName: "settings.back"; leadingIcon: "chevron-left"; text: qsTrId("common.back"); onClicked: AppState.closeSettings() }
            Text { text: qsTrId("common.settings"); width: parent.width - 2 * parent.padding; fontSizeMode: Text.HorizontalFit; minimumPixelSize: 24; font.family: Theme.fontHeading; font.weight: Font.ExtraBold; font.pixelSize: Theme.px(36); color: Theme.ink; Accessible.role: Accessible.Heading; Accessible.name: text }

            Flickable {
                width: parent.width - (Theme.space8 + Theme.space2) * 2
                height: parent.height - 200
                contentHeight: wideBody.implicitHeight
                clip: true
                SettingsBody { id: wideBody; width: parent.width }
            }
        }

        Rectangle {
            width: parent.width / 2
            height: parent.height
            color: Theme.surface

            Rectangle { anchors.left: parent.left; width: 2; height: parent.height; color: Theme.divider }

            Column {
                anchors.centerIn: parent
                spacing: Theme.space4

                // Made for the wide layout only: the narrow one has no room
                // for it and the cube is most of what this screen costs to make.
                Loader {
                    id: previewLoader
                    active: root.wide
                    sourceComponent: Cube3DView {
                        width: 280; height: 280
                        // Top, front and right side, however far round it has spun, and a drag
                        // tips it towards the viewer from wherever it has got to.
                        homeRotation: Qt.vector3d(0, 0, 0)
                        viewPitch: 24
                        viewYaw: -32
                        dragTurnsView: true
                        shaderStyle: SettingsState.shaderStyleIndex
                        autoRotate: SettingsState.cubeAutoRotate
                        autoRotateSpeed: SettingsState.rotateSpeedValue
                        showStats: SettingsState.statsForNerds
                        LayoutMirroring.enabled: false
                        LayoutMirroring.childrenInherit: true
                    }
                }

                AppButton {
                    anchors.horizontalCenter: parent.horizontalCenter
                    variant: "secondary"
                    objectName: "settings.testTurn"
                    text: qsTrId("settings.dev.testTurn")
                    onClicked: {
                        var axes = ["x", "y", "z"];
                        var layers = [-1, 0, 1];
                        var axis = axes[Math.floor(Math.random() * 3)];
                        var layer = layers[Math.floor(Math.random() * 3)];
                        // Demonstrates Instructional Glow's active-layer hook
                        // using the same layer being turned - a stand-in for
                        // "this is the layer you're about to move" until the
                        // solve-visualisation session wires up real data.
                        if (previewLoader.item === null)
                            return;
                        previewLoader.item.highlightedLayer = { axis: axis, layer: layer };
                        previewLoader.item.turnLayer(axis, layer, true);
                    }
                }
            }
        }
    }

    // settings.confirm-clear: over whichever layout is on show.
    ConfirmDialog {
        objectName: "settings.clearDialog"
        open: root.confirmingClear
        restoreFocusTo: root
        title: qsTrId("history.clear.title")
        body: qsTrId("history.clear.body", SolveHistory.count)
        keepText: qsTrId("history.clear.keep")
        confirmText: qsTrId("history.clear.confirm")
        onKept: root.confirmingClear = false
        onConfirmed: {
            SolveHistory.clear();
            root.confirmingClear = false;
        }
    }
}
