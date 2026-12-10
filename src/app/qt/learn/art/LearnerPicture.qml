// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
import QtQuick
import Cubeulator

// One of the twelve pictures a learner's card can carry. A stub until package P4
// draws them: it takes the room and shows nothing.
Item {
    // Which one, 0 to 11.
    property int picture: 0

    implicitWidth: 96
    implicitHeight: 96
}
