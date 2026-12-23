// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
import QtQuick
import Cubeulator

// Who wants to learn? (docs/design/screens/learners.md): how a person gets back to
// their place where more than one may have been learning.
//
//   - With picture cards (a family's device, or the web once someone has added a
//     person): a card for each, and one for someone new; two across on a phone's
//     width, a row of large ones when wide. With one card there is nothing to
//     choose: Carry on, and Not me.
//   - On the web before then: Good to see you again, with Carry on and Start from lesson 1.
//   - Picking a picture, for someone new or for the one learning.
//
// What there is comes from LearnerStore.
Rectangle {
    id: root
    color: Theme.paper
    readonly property bool wide: width >= Theme.wideBreakpoint
    readonly property var people: LearnerStore.learners

    // A picture is being picked: "add" for someone new, "picture" for the
    // current learner's own card. "" otherwise.
    property string choosing: ""
    // The picking was asked for from the path's menu: leaving it goes back there.
    property bool fromPath: false
    // The card a dialog is asking about removing, or null.
    property var removing: null
    property bool askingFresh: false

    // What is on show (the states of journey.md).
    readonly property string view: root.choosing !== "" ? "choosing"
        : !LearnerStore.showsCards ? "welcome"
        : root.people.length === 1 ? "one" : "cards"
    readonly property bool welcoming: root.view === "welcome"
    readonly property bool addingSomeone: root.choosing === "add"
    readonly property bool pickingOwn: root.choosing === "picture"

    function startChoosing(what) {
        if (what === "add") {
            chooser.picture = root.unusedPicture();
            chooser.name = "";
        } else {
            chooser.picture = LearnerStore.current.picture;
            chooser.name = LearnerStore.current.name;
        }
        root.choosing = what;
        body.contentY = 0;
        root.forceActiveFocus();
    }

    // A picture no card has yet, to start someone new off with.
    function unusedPicture() {
        const used = root.people.map(learner => learner.picture);
        for (let picture = 0; picture < 12; ++picture) {
            if (used.indexOf(picture) < 0)
                return picture;
        }
        return 0;
    }

    function stopChoosing() {
        if (root.fromPath) {
            AppState.openPath();
            return;
        }
        root.choosing = "";
        root.forceActiveFocus();
    }

    function picked() {
        if (root.choosing === "add") {
            const id = LearnerStore.add(chooser.picture, chooser.name);
            if (id !== 0)
                root.openPathAs(id);
        } else {
            LearnerStore.setPicture(chooser.picture, chooser.name);
            root.stopChoosing();
        }
    }

    // Their own path, in the course they are in.
    function openPathAs(id) {
        if (!LearnerStore.select(id))
            return;
        Learn.course = LearnerWords.course(LearnerStore.current);
        AppState.openPath();
    }

    // On the web, Carry on goes straight back into the lesson.
    function carryOn() {
        const learner = LearnerStore.current;
        if (root.view !== "welcome" || learner.finished) {
            root.openPathAs(learner.id);
            return;
        }
        LearnerStore.select(learner.id);
        AppState.openLesson(learner.upTo);
    }

    function startFresh() {
        LearnerStore.remove(LearnerStore.current.id);
        AppState.openLesson(Learn.Meet3);
    }

    function removeCard() {
        const id = root.removing.id;
        root.removing = null;
        LearnerStore.remove(id);
        // With the last card gone it is the first time again, and there is
        // nothing to choose between.
        if (LearnerStore.opensOn === "path")
            AppState.openPath();
    }

    function goBack() {
        if (root.choosing !== "")
            root.stopChoosing();
        else
            AppState.closeLearn();
    }

    focus: true
    Component.onCompleted: {
        forceActiveFocus();
        const asked = LearnerStore.takeRequest();
        if (asked !== "") {
            root.fromPath = true;
            root.startChoosing(asked);
        }
    }
    Keys.onEscapePressed: root.goBack()
    Keys.onBackPressed: root.goBack()
    Accessible.role: Accessible.Pane
    Accessible.name: titleText.text

    Item {
        id: bar
        width: parent.width
        height: Math.max(64, titleText.implicitHeight + 2 * Theme.space3)

        AppButton {
            id: back
            objectName: "learners.back"
            anchors.left: parent.left; anchors.leftMargin: Theme.space3
            anchors.verticalCenter: parent.verticalCenter
            variant: "ghost"; leadingIcon: "chevron-left"
            text: qsTrId("common.back")
            onClicked: root.goBack()
        }
        Text {
            id: titleText
            objectName: "learners.title"
            anchors.left: back.right; anchors.leftMargin: Theme.space2
            anchors.right: parent.right; anchors.rightMargin: Theme.space3
            anchors.verticalCenter: parent.verticalCenter
            text: root.welcoming ? qsTrId("learn.cards.welcome")
                : root.addingSomeone ? qsTrId("learn.cards.someoneNew")
                : root.pickingOwn ? qsTrId("learn.cards.pickPicture")
                : qsTrId("learn.cards.title")
            wrapMode: Text.Wrap
            font.family: Theme.fontHeading; font.weight: Font.ExtraBold; font.pixelSize: Theme.px(22)
            color: Theme.ink
            Accessible.role: Accessible.Heading
            Accessible.name: text
        }
        Rectangle { anchors.bottom: parent.bottom; width: parent.width; height: 2; color: Theme.divider }
    }

    Flickable {
        id: body
        anchors.top: bar.bottom; anchors.bottom: parent.bottom
        width: parent.width
        contentWidth: width
        contentHeight: column.height + Theme.space6 * 2
        boundsBehavior: Flickable.StopAtBounds
        clip: true

        Column {
            id: column
            y: Theme.space6
            x: Theme.space4
            width: body.width - Theme.space4 * 2
            spacing: Theme.space6

            // ---- the cards ----------------------------------------------------
            Grid {
                id: cards
                visible: root.view === "one" || root.view === "cards"
                anchors.horizontalCenter: parent.horizontalCenter

                readonly property bool alone: root.view === "one"
                readonly property int count: root.people.length + (newCard.visible ? 1 : 0)
                readonly property real cardWidth: cards.alone ? Math.min(220, column.width)
                    : root.wide ? 200 : Math.floor((column.width - spacing) / 2)

                spacing: Theme.space3
                columns: cards.alone ? 1
                    : !root.wide ? 2
                    : Math.max(1, Math.min(cards.count, Math.floor((column.width + spacing) / (cards.cardWidth + spacing))))

                Repeater {
                    model: root.view === "one" || root.view === "cards" ? root.people : []
                    delegate: Column {
                        id: person
                        required property var modelData
                        required property int index
                        spacing: Theme.space1

                        LearnerCard {
                            objectName: "learners.card" + (person.index + 1)
                            width: cards.cardWidth
                            large: root.wide
                            learner: person.modelData
                            onClicked: root.openPathAs(person.modelData.id)
                        }
                        AppButton {
                            objectName: "learners.remove" + (person.index + 1)
                            anchors.horizontalCenter: parent.horizontalCenter
                            variant: "ghost"
                            maxWidth: cards.cardWidth
                            text: qsTrId("learn.cards.remove")
                            accessibleName: qsTrId("learn.cards.remove.name").arg(LearnerWords.name(person.modelData))
                            onClicked: root.removing = person.modelData
                        }
                    }
                }
                LearnerCard {
                    id: newCard
                    objectName: "learners.someoneNew"
                    visible: root.view === "cards" && LearnerStore.canAdd
                    width: cards.cardWidth
                    large: root.wide
                    onClicked: {
                        root.fromPath = false;
                        root.startChoosing("add");
                    }
                }
            }

            // ---- coming back, on the web ----------------------------------------
            Text {
                objectName: "learners.upTo"
                visible: root.view === "welcome"
                width: parent.width
                text: LearnerStore.current.finished
                    ? qsTrId("learn.cards.allDone")
                    : qsTrId("learn.cards.welcome.upTo").arg(LessonText.title(LearnerStore.current.upTo))
                horizontalAlignment: Text.AlignHCenter
                wrapMode: Text.Wrap
                font.family: Theme.fontHeading; font.pixelSize: Theme.px(18)
                color: Theme.ink
            }

            // ---- the buttons under one card, or under Good to see you again ---------------
            Column {
                visible: root.view === "one" || root.view === "welcome"
                anchors.horizontalCenter: parent.horizontalCenter
                width: Math.min(column.width, 320)
                spacing: Theme.space3

                AppButton {
                    objectName: "learners.carryOn"
                    width: parent.width
                    variant: "primary"; block: true
                    trailingIcon: "chevron-right"
                    text: qsTrId("common.carryOn")
                    onClicked: root.carryOn()
                }
                AppButton {
                    objectName: "learners.notMe"
                    visible: root.view === "one" && LearnerStore.canAdd
                    width: parent.width
                    variant: "secondary"; block: true
                    text: qsTrId("learn.cards.notMe")
                    onClicked: {
                        root.fromPath = false;
                        root.startChoosing("add");
                    }
                }
                AppButton {
                    objectName: "learners.startFresh"
                    visible: root.view === "welcome"
                    width: parent.width
                    variant: "secondary"; block: true
                    text: qsTrId("learn.cards.startFresh")
                    onClicked: root.askingFresh = true
                }
            }

            // ---- picking a picture ------------------------------------------------
            PictureChooser {
                id: chooser
                objectName: "learners.chooser"
                visible: root.view === "choosing"
                width: parent.width
                wide: root.wide
                onAccepted: root.picked()
                onCancelled: root.stopChoosing()
            }
        }
    }

    ConfirmDialog {
        objectName: "learners.removeDialog"
        open: root.removing !== null
        title: root.removing === null ? ""
            : qsTrId("learn.cards.remove.title").arg(LearnerWords.name(root.removing))
        body: qsTrId("learn.cards.remove.body")
        keepText: qsTrId("learn.cards.remove.keep")
        confirmText: qsTrId("learn.cards.remove")
        restoreFocusTo: root
        onKept: root.removing = null
        onConfirmed: root.removeCard()
    }

    ConfirmDialog {
        objectName: "learners.freshDialog"
        open: root.askingFresh
        title: qsTrId("learn.cards.startFresh.title")
        body: qsTrId("learn.cards.startFresh.body")
        keepText: qsTrId("learn.cards.startFresh.keep")
        confirmText: qsTrId("learn.cards.startFresh")
        restoreFocusTo: root
        onKept: root.askingFresh = false
        onConfirmed: {
            root.askingFresh = false;
            root.startFresh();
        }
    }
}
