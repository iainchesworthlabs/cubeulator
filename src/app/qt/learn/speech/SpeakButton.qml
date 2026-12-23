// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
import QtQuick
import Cubeulator

// The speaker button beside a lesson's words, a hint or a check's answer:
// give it the words, and an objectName. It is there only where the device has a
// voice for the app's language, and a Column or a Row gives it no room where it
// is not.
//
// Nothing talks until someone presses one. From then on the learner has asked to
// be read to (ReadAloud.wanted, kept on their card), and each of these reads
// new words as they come up. Pressing one while it is reading stops it, and the
// learner is no longer read to. Words that go off the screen stop being read,
// and are not read again by themselves when they come back: a lesson would
// start over every time its help was closed.
Item {
    id: root

    // What pressing it reads out.
    property string words: ""

    // For a sheet that keeps Tab to itself: where Tab and Shift+Tab go from the
    // button, and the button, for them to come to. Left alone, Tab goes on as it
    // does from any other.
    property Item tabTo: null
    readonly property Item control: button

    // What this button last had read, and whether that is still being read.
    property string said: ""
    readonly property bool reading: said !== "" && ReadAloud.reading === said

    visible: ReadAloud.available
    implicitWidth: button.implicitWidth
    implicitHeight: button.implicitHeight

    function read() {
        said = words;
        ReadAloud.say(words);
    }
    function hush() {
        if (reading)
            ReadAloud.stop();
    }
    // Reads words that have just come up, to a learner who is read to, unless
    // this button has read them already.
    function offer() {
        if (visible && ReadAloud.wanted && words !== "" && words !== said)
            read();
    }

    // Later, once: a screen being put together changes both several times.
    onWordsChanged: {
        hush();
        Qt.callLater(root.offer);
    }
    onVisibleChanged: {
        if (visible)
            Qt.callLater(root.offer);
        else
            hush();
    }
    Component.onCompleted: Qt.callLater(root.offer)
    Component.onDestruction: hush()

    AppButton {
        id: button
        anchors.fill: parent
        variant: "ghost"
        KeyNavigation.tab: root.tabTo
        KeyNavigation.backtab: root.tabTo
        text: root.reading ? qsTrId("learn.speak.stop") : qsTrId("learn.speak.button")
        onClicked: {
            if (root.reading) {
                ReadAloud.wanted = false;
                ReadAloud.stop();
            } else {
                ReadAloud.wanted = true;
                root.read();
            }
        }
    }
}
