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

    // The solve that was left part-way, if there is one: the newest unfinished
    // one in the history, which is the only one that can be carried on
    // (SolveHistory.carryOnId, 0 when there is none). The card offers it above
    // the two choices, in both layouts.
    readonly property bool hasUnfinished: SolveHistory.carryOnId !== 0
    readonly property var unfinished:
        hasUnfinished ? SolveHistory.entry(SolveHistory.carryOnId) : ({})
    // The dialog that asks before the solve is thrown away, and what a screen
    // reader is told once it has been.
    property bool confirmingDiscard: false
    property string announcement: ""

    // The card of an unfinished solve (docs/design/screens/home.md,
    // home.resume): what it is and how far it got, in the mono face, then
    // Carry on and Discard. It says what was pressed and leaves the doing to
    // the screen (an inline component does not see the ids around it).
    component ResumeCard: Rectangle {
        id: card
        // The turn reached and the number of turns, for the line beneath the title.
        property int turn: 0
        property int turns: 0
        signal carryOn()
        signal discard()

        implicitHeight: cardColumn.implicitHeight + 2 * Theme.space3
        height: implicitHeight
        color: Theme.surface
        border.width: 2
        border.color: Theme.divider

        Accessible.role: Accessible.Grouping
        Accessible.name: qsTrId("home.resume.title")
        Accessible.description: cardBody.text

        Column {
            id: cardColumn
            anchors.left: parent.left; anchors.right: parent.right
            anchors.top: parent.top
            anchors.margins: Theme.space3
            spacing: Theme.space2

            Text {
                width: parent.width
                text: qsTrId("home.resume.title")
                wrapMode: Text.Wrap
                font.family: Theme.fontHeading; font.weight: Font.ExtraBold; font.pixelSize: Theme.px(17)
                color: Theme.ink
                Accessible.ignored: true
            }
            Text {
                id: cardBody
                width: parent.width
                // In the reader's own digits.
                text: qsTrId("home.resume.body")
                    .arg(Qt.locale(Qt.uiLanguage).toString(card.turn))
                    .arg(Qt.locale(Qt.uiLanguage).toString(card.turns))
                wrapMode: Text.Wrap
                font.family: Theme.fontMono; font.pixelSize: Theme.px(13)
                color: Theme.inkMuted(0.7)
                Accessible.ignored: true
            }
            Flow {
                width: parent.width
                spacing: Theme.space2
                AppButton {
                    objectName: "launch.carryOn"
                    variant: "primary"
                    text: qsTrId("common.carryOn")
                    maxWidth: parent.width
                    onClicked: card.carryOn()
                }
                AppButton {
                    objectName: "launch.discard"
                    variant: "ghost"
                    text: qsTrId("home.resume.discard")
                    maxWidth: parent.width
                    onClicked: card.discard()
                }
            }
        }
    }

    // One of the two things the app is for: solving the cube for you, and
    // teaching you to. The two are the same size and the same red, each with a
    // picture, its name and a line about it; everything else on this screen is
    // plainly lesser.
    component Choice: AppButton {
        id: choice
        property string line: ""
        property Component picture
        variant: "primary"
        ownContent: true
        accessibleDescription: choice.line
        implicitHeight: Math.max(84, choiceWords.implicitHeight + 2 * Theme.space3)
        height: implicitHeight

        Rectangle {
            id: tile
            anchors.left: parent.left; anchors.leftMargin: Theme.space3
            anchors.verticalCenter: parent.verticalCenter
            width: 56; height: 56
            color: Theme.paper
            Loader {
                anchors.centerIn: parent
                sourceComponent: choice.picture
            }
        }
        Column {
            id: choiceWords
            anchors.left: tile.right; anchors.leftMargin: Theme.space3
            anchors.right: chevron.left; anchors.rightMargin: Theme.space2
            anchors.verticalCenter: parent.verticalCenter
            spacing: 2
            Text {
                width: parent.width
                text: choice.text
                wrapMode: Text.Wrap
                font.family: Theme.fontHeading; font.weight: Font.ExtraBold; font.pixelSize: Theme.px(20)
                color: Theme.paper
                Accessible.ignored: true
            }
            Text {
                width: parent.width
                text: choice.line
                wrapMode: Text.Wrap
                font.family: Theme.fontHeading; font.weight: Font.Bold; font.pixelSize: Theme.px(13)
                color: Theme.paper
                Accessible.ignored: true
            }
        }
        Icon {
            id: chevron
            anchors.right: parent.right; anchors.rightMargin: Theme.space3
            anchors.verticalCenter: parent.verticalCenter
            width: 20; height: 20
            name: "chevron-right"
            strokeWidth: 3
            color: Theme.paper
        }
    }
    Component {
        id: cameraPicture
        Icon { width: 34; height: 34; name: "camera"; color: Theme.accent }
    }
    // A scholar's cap, drawn with the camera's line.
    Component {
        id: learnPicture
        Canvas {
            width: 38; height: 38
            Accessible.ignored: true
            readonly property color ink: Theme.accent
            onInkChanged: requestPaint()
            onPaint: {
                const ctx = getContext("2d");
                ctx.reset();
                ctx.clearRect(0, 0, width, height);
                ctx.scale(width / 24, height / 24);
                ctx.strokeStyle = ink;
                ctx.lineWidth = 1.8;
                ctx.lineJoin = "round";
                ctx.lineCap = "round";
                // The board, the cap under it and the tassel.
                ctx.beginPath();
                ctx.moveTo(1.5, 9); ctx.lineTo(12, 4); ctx.lineTo(22.5, 9); ctx.lineTo(12, 14);
                ctx.closePath();
                ctx.stroke();
                ctx.beginPath();
                ctx.moveTo(6, 11.5); ctx.lineTo(6, 17);
                ctx.bezierCurveTo(9, 20.5, 15, 20.5, 18, 17);
                ctx.lineTo(18, 11.5);
                ctx.stroke();
                ctx.beginPath();
                ctx.moveTo(22.5, 9); ctx.lineTo(22.5, 16);
                ctx.stroke();
            }
        }
    }

    // ---- narrow (phone) ----
    Column {
        visible: !root.wide
        anchors.fill: parent
        anchors.margins: Theme.space6
        spacing: Theme.space4

        Text {
            id: narrowName
            text: qsTrId("app.name")
            font.capitalization: Font.AllUppercase
            color: Theme.accentOnPage
            font.family: Theme.fontHeading
            font.pixelSize: Theme.px(11)
            font.letterSpacing: 1.6
            Accessible.role: Accessible.Heading
            Accessible.name: text
        }

        Item {
            id: cubeRoom
            width: parent.width
            // What the name and the buttons under it leave.
            height: Math.max(0, root.height - 2 * Theme.space6 - 2 * Theme.space4
                                - narrowName.height - narrowMenu.height)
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
                    // Top, front and right side, however far round it has spun, and a drag
                    // tips it towards the viewer from wherever it has got to.
                    homeRotation: Qt.vector3d(0, 0, 0)
                    viewPitch: 24
                    viewYaw: -32
                    dragTurnsView: true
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
            id: narrowMenu
            width: parent.width
            spacing: Theme.space2

            ResumeCard {
                width: parent.width
                objectName: "launch.resumeCard"
                visible: root.hasUnfinished
                turn: root.unfinished.turn || 0; turns: root.unfinished.turns || 0
                onCarryOn: AppState.resumeSolve(SolveHistory.carryOnId)
                onDiscard: root.confirmingDiscard = true
            }
            Choice {
                width: parent.width
                objectName: "launch.startScan"
                text: qsTrId("home.scan"); line: qsTrId("home.scan.line")
                picture: cameraPicture
                onClicked: AppState.beginScan()
            }
            Choice {
                width: parent.width
                objectName: "launch.learn"
                text: qsTrId("learn.home"); line: qsTrId("learn.home.line")
                picture: learnPicture
                onClicked: AppState.openLearn()
            }
            Flow {
                width: parent.width
                spacing: Theme.space2
                AppButton {
                    objectName: "launch.other"; variant: "ghost"; text: qsTrId("home.other")
                    maxWidth: parent.width
                    onClicked: AppState.openEntry()
                }
                AppButton {
                    objectName: "launch.solveHistory"; variant: "ghost"; text: qsTrId("home.history")
                    maxWidth: parent.width
                    onClicked: AppState.openHistory()
                }
                AppButton {
                    objectName: "launch.help"; variant: "ghost"; text: qsTrId("common.help")
                    maxWidth: parent.width
                    onClicked: AppState.openHelp()
                }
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
                color: Theme.accentOnPage
                font.family: Theme.fontHeading
                font.pixelSize: Theme.px(11)
                font.letterSpacing: 1.8
            }

            Column {
                id: hero
                anchors.left: parent.left
                anchors.right: parent.right
                anchors.leftMargin: leftPane.pad
                anchors.rightMargin: leftPane.pad
                // Centred, as long as it has room to be: a longer translation (or a wider
                // face) makes it taller than the pane's middle has room for, and a column
                // that grows evenly up and down then sets its last row of buttons over the
                // footer's. It is moved off the middle only as far as keeps it between the
                // product name (and Help, beside it) and the footer.
                anchors.verticalCenter: parent.verticalCenter
                readonly property real centred: leftPane.height / 2 - height / 2
                anchors.verticalCenterOffset:
                    Math.max(wideHelp.y + wideHelp.height,
                             Math.min(centred, footer.y - Theme.space2 - height)) - centred
                spacing: Theme.space3
                // What the headline has to itself: the room between the name and
                // the footer, less everything under it.
                readonly property real headlineRoom:
                    footer.y - wideHelp.y - wideHelp.height - Theme.space2
                    - gap.height - wideScan.height - wideLearn.height - wideMore.height - 4 * spacing
                    - (wideResume.visible ? wideResume.height + spacing : 0)
                Text {
                    text: qsTrId("app.tagline")
                    color: Theme.ink
                    font.family: Theme.fontHeading
                    font.weight: Font.ExtraBold
                    font.pixelSize: Theme.px(44)
                    lineHeight: 0.98
                    lineHeightMode: Text.ProportionalHeight
                    // The line break is the author's; a longer line is not cut
                    // off or run into the other pane, it wraps.
                    width: parent.width
                    wrapMode: Text.WordWrap
                    // Set smaller only where it would push the buttons into the
                    // footer: a long translation at a large text size.
                    height: Math.min(implicitHeight, Math.max(0, hero.headlineRoom))
                    fontSizeMode: Text.VerticalFit
                    minimumPixelSize: 28
                    // Left out where not even the smallest size holds it: a short
                    // window with the card of an unfinished solve on it, or a
                    // long translation at a large text size. The buttons come
                    // first; the name above says what the app is.
                    visible: contentHeight <= height + 0.5
                    Accessible.role: Accessible.Heading
                    Accessible.name: text
                }
                Item { id: gap; width: 1; height: Theme.space2 }
                ResumeCard {
                    id: wideResume
                    objectName: "launch.resumeCard"
                    width: Math.min(420, parent.width)
                    visible: root.hasUnfinished
                    turn: root.unfinished.turn || 0; turns: root.unfinished.turns || 0
                    onCarryOn: AppState.resumeSolve(SolveHistory.carryOnId)
                    onDiscard: root.confirmingDiscard = true
                }
                Choice {
                    id: wideScan
                    width: Math.min(420, parent.width)
                    objectName: "launch.startScan"
                    text: qsTrId("home.scan"); line: qsTrId("home.scan.line")
                    picture: cameraPicture
                    onClicked: AppState.beginScan()
                }
                Choice {
                    id: wideLearn
                    width: Math.min(420, parent.width)
                    objectName: "launch.learn"
                    text: qsTrId("learn.home"); line: qsTrId("learn.home.line")
                    picture: learnPicture
                    onClicked: AppState.openLearn()
                }
                Flow {
                    id: wideMore
                    width: parent.width
                    spacing: Theme.space2
                    AppButton {
                        objectName: "launch.other"; variant: "ghost"; text: qsTrId("home.other")
                        maxWidth: parent.width
                        onClicked: AppState.openEntry()
                    }
                    AppButton {
                        objectName: "launch.solveHistory"; variant: "ghost"; text: qsTrId("home.history")
                        maxWidth: parent.width
                        onClicked: AppState.openHistory()
                    }
                }
            }

            // At the pane's top corner, across from the name: the rows under the two
            // choices and the footer have no room left at the largest text.
            AppButton {
                id: wideHelp
                objectName: "launch.help"; variant: "ghost"; text: qsTrId("common.help")
                anchors.right: parent.right
                anchors.rightMargin: leftPane.pad
                anchors.verticalCenter: appName.verticalCenter
                onClicked: AppState.openHelp()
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
                    // Top, front and right side, however far round it has spun, and a drag
                    // tips it towards the viewer from wherever it has got to.
                    homeRotation: Qt.vector3d(0, 0, 0)
                    viewPitch: 24
                    viewYaw: -32
                    dragTurnsView: true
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

    // What a screen reader is told once the card has gone: the list changes
    // under it, so there is no control left to carry the news.
    Announcer {
        objectName: "launch.announcement"
        message: root.announcement
        // Said again if it is the same twice: each is news.
        repeatAfter: 0
    }

    // Last, so that it is over everything. The safe choice leaves the solve be.
    ConfirmDialog {
        objectName: "launch.discardDialog"
        open: root.confirmingDiscard
        restoreFocusTo: root
        title: qsTrId("home.discard.title")
        body: qsTrId("home.discard.body")
        keepText: qsTrId("home.discard.keep")
        confirmText: qsTrId("home.resume.discard")
        onKept: root.confirmingDiscard = false
        onConfirmed: {
            // The solve and its place in the history go together: there is
            // nothing left to carry on, and none to look back at.
            SolveHistory.remove(SolveHistory.carryOnId);
            root.confirmingDiscard = false;
            root.announcement = "";  // so that the same news twice is two changes
            root.announcement = qsTrId("history.a11y.deleted");
        }
    }
}
