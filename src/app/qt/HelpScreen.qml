// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
import QtQuick
import Cubeulator

// Help (docs/design/screens/help.md): short answers to the things that go wrong,
// written to be read with a cube in the other hand. Nothing here needs the
// internet.
//
// One scrolling column at every size, at most 640 wide, centred from medium up,
// under a top bar of back and the title.
//   - help.topics: a row for each topic. A row opens
//   - the topic: its paragraphs, with the topic's name as the title. The holding
//     topic has a picture of the cube, held as the words say, above them.
//
// It is over the screen it was opened from (Main.qml), which is there as it was
// when it is closed. Opened at a topic (AppState.helpTopic), back closes it;
// opened at the list, back from a topic is the list.
Rectangle {
    id: root
    color: Theme.paper

    // The topic being read; "" is the list.
    property string topic: AppState.helpTopic
    // Opened straight at a topic, by the screen that needed it.
    readonly property bool direct: AppState.helpTopic !== ""

    // In the order they are listed. The keyboard is a computer's topic.
    readonly property var topics: [
        { key: "howItWorks", title: qsTrId("help.howItWorks") },
        { key: "scanning", title: qsTrId("help.scanning") },
        { key: "entering", title: qsTrId("help.entering") },
        { key: "holding", title: qsTrId("help.holding") },
        { key: "turns", title: qsTrId("help.turns") },
        { key: "lost", title: qsTrId("help.lost") },
        { key: "cubes", title: qsTrId("help.cubes") },
        { key: "notation", title: qsTrId("help.notation") }
    ].concat(AppState.isMobile ? [] : [{ key: "keys", title: qsTrId("help.keys") }])

    readonly property int topicIndex: topics.findIndex(function (t) { return t.key === root.topic; })
    readonly property string title: topicIndex < 0 ? qsTrId("help.title") : topics[topicIndex].title

    // The words of the topic, as { text, heading } in order. A body in the
    // catalogue is paragraphs with a blank line between them.
    readonly property var parts: {
        switch (root.topic) {
        case "howItWorks":
            return [heading(qsTrId("firstRun.step1.title")), words(qsTrId("firstRun.step1.body")),
                    heading(qsTrId("firstRun.step2.title")), words(qsTrId("firstRun.step2.body")),
                    heading(qsTrId("firstRun.step3.title")), words(qsTrId("firstRun.step3.body")),
                    heading(qsTrId("firstRun.need.title")),
                    words(qsTrId("firstRun.need.cube")), words(qsTrId("firstRun.need.light"))];
        case "scanning": return paragraphs(qsTrId("help.scanning.body"));
        case "entering": return paragraphs(qsTrId("help.entering.body"));
        case "holding":
            return [heading(qsTrId("solve.holdLine.hold").arg(qsTrId("colour.word.yellow")).arg(qsTrId("colour.word.green")))]
                .map(function (line) { line.name = "help.holdLine"; return line; })
                .concat(paragraphs(qsTrId("help.holding.body")));
        case "turns": return paragraphs(qsTrId("help.turns.body"));
        case "lost": return paragraphs(qsTrId("help.lost.body"));
        case "cubes": return paragraphs(qsTrId("help.cubes.body"));
        case "notation": return paragraphs(qsTrId("help.notation.body"));
        case "keys": return paragraphs(qsTrId("help.keys.body"));
        }
        return [];
    }
    function heading(text) { return { text: text, heading: true }; }
    function words(text) { return { text: text, heading: false }; }
    function paragraphs(body) { return body.split("\n\n").map(root.words); }

    function open(key) {
        root.topic = key;
        scroller.contentY = 0;
        // The row that was pressed has gone; the keys scroll the text.
        root.forceActiveFocus();
    }

    function goBack() {
        if (root.topic === "" || root.direct) {
            AppState.closeHelp();
            return;
        }
        const from = root.topicIndex;
        root.topic = "";
        scroller.contentY = 0;
        const row = rows.itemAt(from);
        if (row)
            row.forceActiveFocus(Qt.BacktabFocusReason);
    }

    // Hands are on the keys: back leaves, one level at a time, and in a topic the
    // arrows and the page keys scroll.
    focus: true
    Component.onCompleted: forceActiveFocus()
    Keys.onEscapePressed: root.goBack()
    Keys.onBackPressed: root.goBack()
    Keys.onPressed: (event) => {
        if (root.topic === "")
            return;
        const page = scroller.height - 40;
        const limit = Math.max(0, scroller.contentHeight - scroller.height);
        let y = scroller.contentY;
        switch (event.key) {
        case Qt.Key_Down: y += 40; break;
        case Qt.Key_Up: y -= 40; break;
        case Qt.Key_PageDown: y += page; break;
        case Qt.Key_PageUp: y -= page; break;
        case Qt.Key_Home: y = 0; break;
        case Qt.Key_End: y = limit; break;
        default: return;
        }
        scroller.contentY = Math.max(0, Math.min(limit, y));
        event.accepted = true;
    }

    // Entering the screen, and a topic, says what it is.
    Accessible.role: Accessible.Pane
    Accessible.name: root.title
    Announcer { message: root.topic === "" ? "" : root.title }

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
                objectName: "help.back"
                anchors.left: parent.left; anchors.leftMargin: Theme.space3
                anchors.verticalCenter: parent.verticalCenter
                variant: "ghost"; leadingIcon: "chevron-left"
                text: qsTrId("common.back")
                onClicked: root.goBack()
            }
            Text {
                id: titleText
                objectName: "help.title"
                anchors.left: back.right; anchors.leftMargin: Theme.space2
                anchors.right: parent.right; anchors.rightMargin: Theme.space3
                anchors.verticalCenter: parent.verticalCenter
                text: root.title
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
            objectName: "help.scroll"
            anchors.top: bar.bottom; anchors.bottom: parent.bottom
            width: parent.width
            clip: true
            boundsBehavior: Flickable.StopAtBounds
            contentWidth: width
            contentHeight: root.topic === "" ? list.height : paragraphsColumn.y + paragraphsColumn.height + Theme.space6

            function show(item) {
                const top = item.mapToItem(scroller.contentItem, 0, 0).y;
                if (top < contentY)
                    contentY = top;
                else if (top + item.height > contentY + height)
                    contentY = top + item.height - height;
            }

            // help.topics
            Column {
                id: list
                objectName: "help.topics"
                visible: root.topic === ""
                width: parent.width
                Repeater {
                    id: rows
                    model: root.topics
                    delegate: ListRow {
                        required property var modelData
                        required property int index
                        objectName: "help.topic." + modelData.key
                        width: list.width
                        title: modelData.title
                        inset: Theme.space6
                        onClicked: root.open(modelData.key)
                        onActiveFocusChanged: if (activeFocus) scroller.show(this)
                        // The list itself, not the tab chain (which on macOS skips
                        // what Tab does not reach).
                        handlesMoves: true
                        onMoved: (delta) => {
                            const next = rows.itemAt(index + delta);
                            if (next)
                                next.forceActiveFocus(delta > 0 ? Qt.TabFocusReason : Qt.BacktabFocusReason);
                        }
                    }
                }
            }

            // The holding topic's picture: yellow on top and green in front, as the
            // words say, and so orange on the right.
            Loader {
                id: picture
                active: root.topic === "holding"
                visible: active
                anchors.horizontalCenter: parent.horizontalCenter
                y: Theme.space4
                width: active ? Math.min(220, scroller.width - 2 * Theme.space6) : 0
                height: width
                sourceComponent: Cube3DView {
                    objectName: "help.cube"
                    Accessible.role: Accessible.Graphic
                    Accessible.name: qsTrId("solve.hold.body")
                    interactive: false
                    autoRotate: false
                    evenLight: true
                    shaderStyle: SettingsState.shaderStyleIndex
                    homeRotation: Qt.vector3d(0, 0, 0)
                    viewPitch: 24
                    viewYaw: -32
                    topColor: Theme.faceD
                    bottomColor: Theme.faceU
                    frontColor: Theme.faceF
                    backColor: Theme.faceB
                    rightColor: Theme.faceL
                    leftColor: Theme.faceR
                    LayoutMirroring.enabled: false
                    LayoutMirroring.childrenInherit: true
                }
            }

            Column {
                id: paragraphsColumn
                objectName: "help.text"
                visible: root.topic !== ""
                x: Theme.space6
                y: picture.active ? picture.y + picture.height + Theme.space4 : Theme.space6
                // Not so wide that the eye loses the line.
                width: Math.min(scroller.width - 2 * Theme.space6, Theme.px(544))
                spacing: Theme.space3
                Repeater {
                    model: root.parts
                    delegate: Text {
                        required property var modelData
                        objectName: modelData.name || ""
                        width: paragraphsColumn.width
                        text: modelData.text
                        wrapMode: Text.Wrap
                        lineHeight: modelData.heading ? 1.0 : 1.25
                        font.family: Theme.fontHeading
                        font.weight: modelData.heading ? Font.ExtraBold : Font.Normal
                        font.pixelSize: Theme.px(modelData.heading ? 17 : 15)
                        color: Theme.ink
                        Accessible.role: modelData.heading ? Accessible.Heading : Accessible.StaticText
                        Accessible.name: text
                    }
                }
            }
        }
    }
}
