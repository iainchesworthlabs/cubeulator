// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
import QtQuick
import Cubeulator

// About (docs/design/screens/about.md): what the app is, which version, who made
// it and under what licence, and the way to the notices and to the source.
//
// One scrolling column at every size, at most 640 wide, centred from medium up,
// under a top bar of back and the title. Back is Esc: to where About was opened
// from. Built here: the lock-up's name, version and build line with its Copy
// button, the three paragraphs, the Licences and Source code rows, the row that
// copies the text of a fault report, the Developer row that pressing the version
// five times shows, and the small print. Not built, because what it leads to is
// not: Privacy.
Rectangle {
    id: root
    color: Theme.paper

    function goBack() {
        AppState.closeAbout();
    }

    // Five presses of the version - a tap, Return or Space on it, or a screen
    // reader's activate - show the way to Developer. Nothing hints at it; a
    // person who cannot see the row appear is told that it has.
    property string announcement: ""
    function pressVersion() {
        const listed = AppState.developerListed;
        AppState.versionPresses += 1;
        if (AppState.developerListed && !listed)
            root.announcement = qsTrId("developer.title");
    }

    // The control whose text was copied, for two seconds.
    property Item copied: null
    function copy(control, text) {
        AboutInfo.copy(text);
        root.copied = control;
        copiedFor.restart();
        root.announcement = "";  // so that the same news twice is two changes
        root.announcement = qsTrId("about.copied");
    }
    Timer {
        id: copiedFor
        interval: 2000
        onTriggered: root.copied = null
    }

    // The text of a fault report. What goes into it is chosen here and in
    // AboutInfo.faultReport, and the note under the row says what it is: no
    // picture, nothing about the cube, and no camera's name.
    function faultReport() {
        const win = root.Window.window;
        return AboutInfo.faultReport({
            graphics: SettingsState.graphicsApiNames[GraphicsInfo.api] || "",
            cameraFound: CameraController.devices.length > 0,
            language: LanguageManager.currentLanguage,
            theme: SettingsState.themeMode + (Theme.effectiveDark ? " (dark)" : " (light)"),
            textSize: Math.round(Theme.textScale * 100) + "%",
            motion: SettingsState.motion + (Theme.reducedMotion ? " (reduced)" : " (full)"),
            windowWidth: win ? win.width : 0,
            windowHeight: win ? win.height : 0,
            pixelRatio: Screen.devicePixelRatio
        });
    }

    Announcer {
        objectName: "about.announcement"
        // Said again if it is the same twice: each is news.
        repeatAfter: 0
        message: root.announcement
    }

    // Hands are on the keys: back leaves.
    focus: true
    Component.onCompleted: forceActiveFocus()
    Keys.onEscapePressed: root.goBack()
    Keys.onBackPressed: root.goBack()
    // Entering the screen says what it is.
    Accessible.role: Accessible.Pane
    Accessible.name: qsTrId("about.title")

    Item {
        id: column
        width: Math.min(root.width, 640)
        height: parent.height
        anchors.horizontalCenter: parent.horizontalCenter

        // Top bar: back, and the title, which wraps onto as many lines as it
        // needs.
        Item {
            id: bar
            width: parent.width
            height: Math.max(64, titleText.implicitHeight + 2 * Theme.space3)

            AppButton {
                id: back
                objectName: "about.back"
                anchors.left: parent.left; anchors.leftMargin: Theme.space3
                anchors.verticalCenter: parent.verticalCenter
                variant: "ghost"; leadingIcon: "chevron-left"
                text: qsTrId("common.back")
                onClicked: root.goBack()
            }
            Text {
                id: titleText
                objectName: "about.title"
                anchors.left: back.right; anchors.leftMargin: Theme.space2
                anchors.right: parent.right; anchors.rightMargin: Theme.space3
                anchors.verticalCenter: parent.verticalCenter
                text: qsTrId("about.title")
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
            objectName: "about.scroll"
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
                spacing: Theme.space4

                // The lock-up: the name, never translated, and the version in
                // the mono face. Both can be selected, for a bug report.
                Column {
                    width: parent.width
                    spacing: Theme.space1
                    Text {
                        objectName: "about.name"
                        width: parent.width
                        text: qsTrId("app.name")
                        wrapMode: Text.Wrap
                        font.family: Theme.fontHeading; font.weight: Font.ExtraBold; font.pixelSize: Theme.px(32)
                        color: Theme.ink
                        Accessible.role: Accessible.Heading
                        Accessible.name: text
                    }
                    TextEdit {
                        objectName: "about.version"
                        width: parent.width
                        readOnly: true
                        selectByMouse: true
                        activeFocusOnTab: true
                        // Isolated left to right, so that a right-to-left line does not
                        // turn the number's parts round its hyphen.
                        text: qsTrId("about.version").arg(AboutInfo.displayVersion)
                        wrapMode: TextEdit.Wrap
                        font.family: Theme.fontMono; font.pixelSize: Theme.px(14)
                        color: Theme.inkMuted(0.7)
                        selectionColor: Theme.accent
                        Accessible.role: Accessible.StaticText
                        Accessible.name: text
                        Accessible.onPressAction: root.pressVersion()
                        Keys.onPressed: (event) => {
                            if (event.key === Qt.Key_Space || event.key === Qt.Key_Return || event.key === Qt.Key_Enter) {
                                event.accepted = true;
                                if (!event.isAutoRepeat)
                                    root.pressVersion();
                            }
                        }
                        // Beside the selecting, not in place of it.
                        TapHandler { onTapped: root.pressVersion() }
                    }
                    // What it was built for and from, and a button that copies
                    // both lines: selecting text by touch is awkward on a phone.
                    Flow {
                        width: parent.width
                        spacing: Theme.space2
                        TextEdit {
                            objectName: "about.build"
                            // Beside the button where there is room, over it where not.
                            width: Math.min(implicitWidth, parent.width)
                            height: Math.max(implicitHeight, copyBuild.height)
                            verticalAlignment: TextEdit.AlignVCenter
                            readOnly: true
                            selectByMouse: true
                            activeFocusOnTab: true
                            text: qsTrId("about.build").arg(AboutInfo.buildPlatform).arg(AboutInfo.buildRevision)
                            wrapMode: TextEdit.Wrap
                            font.family: Theme.fontMono; font.pixelSize: Theme.px(12)
                            color: Theme.inkMuted(0.7)
                            selectionColor: Theme.accent
                            Accessible.role: Accessible.StaticText
                            Accessible.name: text
                        }
                        AppButton {
                            id: copyBuild
                            objectName: "about.copyBuild"
                            variant: "ghost"
                            maxWidth: parent.width
                            text: root.copied === copyBuild ? qsTrId("about.copied") : qsTrId("about.copyBuild")
                            onClicked: root.copy(copyBuild, AboutInfo.buildLine())
                        }
                    }
                }

                Text {
                    objectName: "about.what"
                    width: parent.width
                    text: qsTrId("about.what")
                    wrapMode: Text.Wrap
                    font.family: Theme.fontHeading; font.pixelSize: Theme.px(15)
                    color: Theme.ink
                }
                Text {
                    objectName: "about.author"
                    width: parent.width
                    text: qsTrId("about.author").arg(AboutInfo.publisher)
                    wrapMode: Text.Wrap
                    font.family: Theme.fontHeading; font.pixelSize: Theme.px(15)
                    color: Theme.ink
                }
                Text {
                    objectName: "about.licence"
                    width: parent.width
                    text: qsTrId("about.licence.binary")
                    wrapMode: Text.Wrap
                    font.family: Theme.fontHeading; font.pixelSize: Theme.px(15)
                    color: Theme.inkMuted(0.7)
                }
                Text {
                    objectName: "about.warranty"
                    width: parent.width
                    text: qsTrId("about.warranty")
                    wrapMode: Text.Wrap
                    font.family: Theme.fontHeading; font.pixelSize: Theme.px(15)
                    color: Theme.inkMuted(0.7)
                }

                // The rows run to the column's edges, not its margins, as a
                // list does: they are in the scroller's width, not the body's.
                Column {
                    id: rows
                    x: -Theme.space6
                    width: scroller.width
                    ListRow {
                        id: licencesRow
                        objectName: "about.licences"
                        title: qsTrId("about.licences")
                        inset: Theme.space6
                        handlesMoves: true
                        onMoved: (delta) => { if (delta > 0) sourceRow.forceActiveFocus(Qt.TabFocusReason); }
                        onClicked: AppState.openLicences()
                    }
                    // The GPL obliges the app to say where its source is, so
                    // this is on the screen, not a level down. The address is
                    // shown whole, so that it can be read and typed.
                    ListRow {
                        id: sourceRow
                        objectName: "about.source"
                        handlesMoves: true
                        onMoved: (delta) => {
                            if (delta < 0)
                                licencesRow.forceActiveFocus(Qt.BacktabFocusReason);
                            else
                                detailsRow.forceActiveFocus(Qt.TabFocusReason);
                        }
                        title: qsTrId("about.source")
                        value: AboutInfo.sourceUrl
                        inset: Theme.space6
                        link: true
                        chevron: false
                        onClicked: Qt.openUrlExternally(AboutInfo.sourceUrl)
                    }
                    ListRow {
                        id: detailsRow
                        objectName: "about.copyDetails"
                        handlesMoves: true
                        onMoved: (delta) => {
                            if (delta < 0)
                                sourceRow.forceActiveFocus(Qt.BacktabFocusReason);
                            else if (developerRow.visible)
                                developerRow.forceActiveFocus(Qt.TabFocusReason);
                        }
                        title: root.copied === detailsRow ? qsTrId("about.copied") : qsTrId("about.copyDetails")
                        note: qsTrId("about.copyDetails.note")
                        inset: Theme.space6
                        chevron: false
                        onClicked: root.copy(detailsRow, root.faultReport())
                    }
                    ListRow {
                        id: developerRow
                        objectName: "about.developer"
                        visible: AppState.developerListed
                        handlesMoves: true
                        onMoved: (delta) => { if (delta < 0) detailsRow.forceActiveFocus(Qt.BacktabFocusReason); }
                        title: qsTrId("developer.title")
                        inset: Theme.space6
                        onClicked: AppState.openDeveloper()
                    }
                }

                Text {
                    objectName: "about.trademark"
                    width: parent.width
                    text: qsTrId("about.trademark")
                    wrapMode: Text.Wrap
                    font.family: Theme.fontHeading; font.pixelSize: Theme.px(12)
                    color: Theme.inkMuted(0.6)
                }
            }
        }
    }
}
