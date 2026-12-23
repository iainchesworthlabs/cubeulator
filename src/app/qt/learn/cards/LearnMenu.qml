// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
import QtQuick
import Cubeulator

// What the learners offer from the path, at the trailing end of its top bar
// (docs/design/screens/learners.md, "The menu on the path"). One button:
//
//   - after a first tick where there are cards, "Select a picture";
//   - otherwise it opens the menu - under the learner's name where they have a
//     card of their own - with what this kind of device offers: Who wants to learn?,
//     Add a person, Change the picture, and Start again (on an iPhone, only that).
//
// The menu and its question cover the window, so they are put there and not in
// the corner this item has.
Item {
    id: root

    property bool open: false
    property bool askingToStartAgain: false
    // The window is told which way the screen reads; what is put there directly
    // does not inherit it from the screen.
    readonly property bool mirrored: LayoutMirroring.enabled
    // What had the keyboard when the menu opened, and gets it back: the button,
    // for someone using the keyboard; the screen, for a pointer, which never
    // gave the button focus.
    property Item focusBefore: null

    implicitWidth: opener.implicitWidth
    implicitHeight: opener.implicitHeight

    // Who wants to learn?, to pick a picture there: "add" for someone new, "picture"
    // for the one learning.
    function pick(what) {
        root.open = false;
        LearnerStore.request(what);
        AppState.openLearners();
    }

    function show() {
        root.focusBefore = root.Window.activeFocusItem;
        root.open = true;
    }

    function close() {
        root.open = false;
        const back = root.focusBefore !== null ? root.focusBefore : opener;
        back.forceActiveFocus();
    }

    AppButton {
        id: opener
        objectName: LearnerStore.wantsPicture ? "learn.pickPicture" : "learn.menu"
        readonly property bool named: LearnerStore.showsCards && LearnerStore.current.pictureChosen
        variant: LearnerStore.wantsPicture ? "secondary" : "ghost"
        leadingIcon: LearnerStore.wantsPicture ? "" : "menu"
        maxWidth: 180
        text: LearnerStore.wantsPicture ? qsTrId("learn.cards.pickPicture")
            : opener.named ? LearnerWords.name(LearnerStore.current)
            : qsTrId("common.more")
        accessibleName: !LearnerStore.wantsPicture && opener.named
            ? qsTrId("learn.cards.menu.name").arg(opener.text) : opener.text
        onClicked: {
            if (LearnerStore.wantsPicture)
                root.pick("picture");
            else
                root.show();
        }
    }

    Item {
        id: sheet
        objectName: "learn.menuSheet"
        parent: root.Window.contentItem
        anchors.fill: parent
        visible: root.open
        focus: root.open
        z: 20
        LayoutMirroring.enabled: root.mirrored
        LayoutMirroring.childrenInherit: true

        Accessible.role: Accessible.Dialog
        Accessible.name: qsTrId("common.more")

        // To a screen reader the path beneath is not there either: without this,
        // VoiceOver can be swiped past the menu to what it covers, and press it
        // (ConfirmDialog does the same).
        onVisibleChanged: {
            if (visible) {
                forceActiveFocus();
                ScreenReader.hideBehind(sheet);
            } else {
                ScreenReader.showBehind(sheet);
            }
        }
        Keys.onEscapePressed: root.close()
        Keys.onBackPressed: root.close()
        // Tab stays in the menu until it closes. What is not offered here is
        // stepped over.
        KeyNavigation.tab: who
        KeyNavigation.backtab: closeItem

        // The path beneath is dimmed, and a press on it closes the menu.
        Rectangle {
            anchors.fill: parent
            color: Theme.ink
            opacity: 0.45
        }
        MouseArea {
            anchors.fill: parent
            onClicked: root.close()
        }

        Rectangle {
            anchors.top: parent.top
            anchors.right: parent.right
            anchors.margins: Theme.space3
            width: Math.min(sheet.width - Theme.space3 * 2, 300)
            height: items.implicitHeight + Theme.space3 * 2
            color: Theme.paper
            border.width: 2
            border.color: Theme.divider

            // Presses on the menu stay on the menu.
            MouseArea { anchors.fill: parent }

            Column {
                id: items
                x: Theme.space3; y: Theme.space3
                width: parent.width - Theme.space3 * 2
                spacing: Theme.space2

                AppButton {
                    id: who
                    objectName: "learn.menu.who"
                    visible: LearnerStore.showsCards
                    width: parent.width
                    variant: "secondary"; block: true
                    text: qsTrId("learn.cards.title")
                    KeyNavigation.tab: addPerson
                    KeyNavigation.backtab: closeItem
                    onClicked: {
                        root.open = false;
                        AppState.openLearners();
                    }
                }
                AppButton {
                    id: addPerson
                    objectName: "learn.menu.add"
                    visible: LearnerStore.deviceKind !== "onePerson"
                    enabled: LearnerStore.canAdd
                    width: parent.width
                    variant: "secondary"; block: true
                    text: qsTrId("learn.cards.addPerson")
                    KeyNavigation.tab: changePicture
                    KeyNavigation.backtab: who
                    onClicked: root.pick("add")
                }
                AppButton {
                    id: changePicture
                    objectName: "learn.menu.picture"
                    visible: LearnerStore.showsCards
                    width: parent.width
                    variant: "secondary"; block: true
                    text: LearnerStore.current.pictureChosen ? qsTrId("learn.cards.changePicture")
                                                             : qsTrId("learn.cards.pickPicture")
                    KeyNavigation.tab: startAgain
                    KeyNavigation.backtab: addPerson
                    onClicked: root.pick("picture")
                }
                AppButton {
                    id: startAgain
                    objectName: "learn.menu.startAgain"
                    width: parent.width
                    variant: "secondary"; block: true
                    text: qsTrId("learn.cards.startAgain")
                    KeyNavigation.tab: closeItem
                    KeyNavigation.backtab: changePicture
                    onClicked: {
                        root.open = false;
                        root.askingToStartAgain = true;
                    }
                }
                AppButton {
                    id: closeItem
                    objectName: "learn.menu.close"
                    width: parent.width
                    variant: "ghost"; block: true
                    text: qsTrId("common.close")
                    KeyNavigation.tab: who
                    KeyNavigation.backtab: startAgain
                    onClicked: root.close()
                }
            }
        }
    }

    ConfirmDialog {
        objectName: "learn.startAgainDialog"
        parent: root.Window.contentItem
        LayoutMirroring.enabled: root.mirrored
        LayoutMirroring.childrenInherit: true
        open: root.askingToStartAgain
        title: qsTrId("learn.cards.startAgain.title")
        body: qsTrId("learn.cards.startAgain.body")
        keepText: qsTrId("learn.cards.startAgain.keep")
        confirmText: qsTrId("learn.cards.startAgain")
        restoreFocusTo: root.focusBefore !== null ? root.focusBefore : opener
        onKept: root.askingToStartAgain = false
        onConfirmed: {
            root.askingToStartAgain = false;
            LearnerStore.startAgain();
            Learn.course = Learn.Cube3;
        }
    }
}
