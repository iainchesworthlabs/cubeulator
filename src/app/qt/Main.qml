// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
import QtQuick
import Cubeulator
import QtQuick.Controls

ApplicationWindow {
    id: root
    width: 900
    height: 640
    visible: true
    title: qsTrId("app.name")
    color: Theme.paper
    // VoiceOver's two-finger gestures (ScreenReader.hpp).
    Component.onCompleted: ScreenReader.install(root)

    // The display stays on while the person's hands are on the cube, not on the
    // device (docs/design/platforms.md, "Keep awake"). KeepAwake lets go by
    // itself when the app is not in front.
    Binding {
        target: KeepAwake
        property: "active"
        value: ["scan", "solve", "lesson"].includes(AppState.screen)
    }

    Loader {
        id: screens
        objectName: "app.screens"
        anchors.fill: parent
        // Help is over it. It is kept, and not drawn, pressed or read out.
        visible: !AppState.helpOpen
        // Right-to-left languages mirror the layout - what is first goes last,
        // the back button and the chevrons change sides. The cube, the camera
        // picture and anything that describes the object in the hand opt out
        // where they are drawn (docs/i18n.md).
        LayoutMirroring.enabled: LanguageManager.rtl
        LayoutMirroring.childrenInherit: true
        // Each screen fades in rather than replacing the last in one frame.
        onLoaded: screenFade.restart()
        sourceComponent: {
            switch (AppState.screen) {
            case "entry": return entryScreen;
            case "colours": return coloursScreen;
            case "permission": return permissionScreen;
            case "scan": return scanScreen;
            case "hold": return holdScreen;
            case "solve": return solveScreen;
            case "settings": return settingsScreen;
            case "history": return historyScreen;
            case "about": return aboutScreen;
            case "licences": return licencesScreen;
            case "developer": return developerScreen;
            case "complete": return completeScreen;
            case "solution": return solutionScreen;
            case "learners": return learnersScreen;
            case "learn": return learnScreen;
            case "lesson": return lessonScreen;
            default: return launchScreen;
            }
        }
    }

    // Help, over the screen it was opened from (AppState.helpOpen).
    Loader {
        objectName: "app.help"
        anchors.fill: parent
        LayoutMirroring.enabled: LanguageManager.rtl
        LayoutMirroring.childrenInherit: true
        active: AppState.helpOpen
        sourceComponent: HelpScreen {}
    }
    Connections {
        target: AppState
        function onHelpOpenChanged() {
            // The keys are the screen's again.
            const screen = screens.item as Item;
            if (!AppState.helpOpen && screen)
                screen.forceActiveFocus();
        }
    }

    NumberAnimation {
        id: screenFade
        target: screens; property: "opacity"
        // Reduced motion: a shorter fade, opacity only (it only ever was).
        from: 0; to: 1; duration: Theme.reducedMotion ? 120 : 280; easing.type: Easing.OutCubic
    }

    // The diagnostics channel is never silent: while it writes, every screen
    // says so, and where (docs/diagnostics.md). Nothing is shown when it is
    // off, which is how the app starts.
    Rectangle {
        objectName: "diagnostics.marker"
        visible: Diagnostics.enabled
        z: 1000
        anchors.left: parent.left; anchors.bottom: parent.bottom
        anchors.margins: Theme.space2
        width: Math.min(markerText.implicitWidth + 2 * Theme.space3, parent.width - 2 * Theme.space2)
        height: markerText.implicitHeight + 2 * Theme.space1
        radius: 6
        color: Qt.rgba(0.08, 0.075, 0.07, 0.78)
        // The camera picture and the cube are not mirrored, and neither is a
        // path.
        LayoutMirroring.enabled: false

        Text {
            id: markerText
            anchors.centerIn: parent
            width: parent.width - 2 * Theme.space3
            elide: Text.ElideMiddle
            text: Diagnostics.framesEnabled
                  ? qsTrId("diagnostics.markerFrames").arg(Diagnostics.directory)
                  : qsTrId("diagnostics.marker").arg(Diagnostics.path)
            color: "#F3F2F2"
            font.family: Theme.fontMono; font.pixelSize: 11
        }
    }

    // E4a: desktop shortcuts and the macOS menu bar.
    // Not on a phone: it needs the desktop shell's singletons (KeepAwake,
    // AppInfo), which AppRuntime registers only where that shell is built.
    Loader {
        active: !AppState.isMobile
        sourceComponent: DesktopShell { window: root }
    }

    Component { id: launchScreen; LaunchScreen {} }
    Component { id: entryScreen; EntryScreen {} }
    Component { id: coloursScreen; ColoursScreen {} }
    Component { id: permissionScreen; PermissionScreen {} }
    Component { id: scanScreen; DirectScanScreen {} }
    Component { id: holdScreen; HoldScreen {} }
    Component { id: solveScreen; SolveScreen {} }
    Component { id: settingsScreen; SettingsScreen {} }
    Component { id: historyScreen; HistoryScreen {} }
    Component { id: aboutScreen; AboutScreen {} }
    Component { id: licencesScreen; LicencesScreen {} }
    Component { id: developerScreen; DeveloperScreen {} }
    Component { id: completeScreen; CompleteScreen {} }
    Component { id: learnersScreen; LearnersScreen {} }
    Component { id: learnScreen; LearnScreen {} }
    Component { id: lessonScreen; LessonScreen {} }
    Component {
        id: solutionScreen
        SolutionScreen {
            source: AppState.solutionSource
            subtitle: AppState.solutionSubtitle
        }
    }
}
