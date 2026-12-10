// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
import QtQuick
import Cubeulator

// The speaker button beside a lesson's words, a hint or a check's answer:
// give it the words, and an objectName. It is there only where the device has a
// voice for the app's language.
Item {
    id: root

    // What pressing it reads out.
    property string words: ""

    visible: ReadAloud.available
    implicitWidth: button.implicitWidth
    implicitHeight: button.implicitHeight

    AppButton {
        id: button
        anchors.fill: parent
        variant: "ghost"
        text: qsTrId("learn.speak.button")
        onClicked: ReadAloud.say(root.words)
    }
}
