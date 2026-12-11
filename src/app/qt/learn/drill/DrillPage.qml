// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
import QtQuick
import Cubeulator

// A page of Practise this or Coming back: a picture (a cube, the camera), the
// words, and the buttons at the bottom under the thumbs. Narrow, the picture is
// above the words; wide (`beside`), it is beside them. Without a picture the words
// are in the middle. The words scroll if they must; the buttons never do.
Item {
    id: page

    property bool beside: false
    property Component picture: null
    // How much of a narrow screen's height the picture has.
    property real pictureShare: 0.42
    default property alias words: column.data
    property alias actions: buttons.data
    // What a screen reader is told when the page, or what it asks, changes.
    property string spoken: ""
    // The picture, once made.
    readonly property Item pictureItem: loader.item

    readonly property bool hasPicture: picture !== null
    readonly property real wordsWidth: beside && hasPicture
        ? Math.round(Math.min(440, Math.max(300, width * 0.46))) : width
    readonly property real margin: beside ? Theme.space6 : Theme.space4
    readonly property real pictureHeight: !hasPicture ? 0 : beside ? height
        : Math.round(Math.max(150, Math.min(width + 56, height * pictureShare,
                                            height - actions.height - 130)))

    // A new thing to read is read from the top.
    function toTop() { flick.contentY = 0; }

    Rectangle {
        visible: page.hasPicture
        x: page.beside ? page.wordsWidth : 0
        width: page.width - x
        height: page.pictureHeight
        color: page.beside ? Theme.surface : "transparent"

        Loader {
            id: loader
            anchors.fill: parent
            anchors.margins: page.beside ? Theme.space4 : Theme.space1
            sourceComponent: page.picture
        }
    }

    Flickable {
        id: flick
        objectName: "drill.words"
        y: page.hasPicture && !page.beside ? page.pictureHeight : 0
        width: page.wordsWidth
        height: Math.max(0, actions.y - y)
        contentWidth: width
        contentHeight: Math.max(page.hasPicture ? 0 : height, column.height + 2 * Theme.space3)
        clip: true
        boundsBehavior: Flickable.StopAtBounds

        Column {
            id: column
            width: Math.min(480, flick.width - 2 * page.margin)
            x: Math.round((flick.width - width) / 2)
            y: !page.hasPicture ? Math.round((flick.contentHeight - height) / 2)
               : page.beside ? Theme.space6 : Theme.space2
            spacing: Theme.space3
        }
    }

    Item {
        id: actions
        anchors.bottom: parent.bottom
        width: page.wordsWidth
        height: buttons.height + 2 * Theme.space3

        Rectangle { width: parent.width; height: 2; color: Theme.divider }

        Column {
            id: buttons
            width: Math.min(480, parent.width - 2 * page.margin)
            anchors.horizontalCenter: parent.horizontalCenter
            y: Theme.space3
            spacing: Theme.space2
        }
    }
}
