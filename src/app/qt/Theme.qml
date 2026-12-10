// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
pragma Singleton
import QtQuick
import Cubeulator

QtObject {
    // "dark" | "light" resolves directly; "system" follows the OS via
    // SystemTheme (a live-reactive wrapper - see its own comment for why
    // that can't just be a binding on Qt.styleHints.colorScheme).
    readonly property bool effectiveDark: SettingsState.themeMode === "dark"
        || (SettingsState.themeMode === "system" && SystemTheme.dark)

    // Whether the person has asked for less motion: in Settings, or by the
    // device's own setting where Settings says "same as this device" (the
    // default). Everything that moves by itself - the cube's idle spin, the lean
    // of the layer to turn, a turn's sweep, the pulses and the fades - asks this,
    // and stands still, or snaps, when it is true (docs/design/system.md, "Motion").
    readonly property bool reducedMotion: SettingsState.motion === "reduced"
        || (SettingsState.motion === "system" && SystemTheme.reducedMotion)

    // How large the person has set text on the device (iOS: Settings > Display &
    // Brightness > Text Size), 1 being the default. Every size of type on a
    // screen goes through px(), and what holds type grows with it. The range is
    // what the screens are tested to hold (tests/i18n/screen_test.cpp, "larger
    // text"): up to the largest of the ordinary sizes; the five larger
    // "accessibility" sizes are held at the top of it.
    readonly property real minTextScale: 0.85
    readonly property real maxTextScale: 1.35
    // Not read-only, so that a test can set it without a device that has.
    property real textScale: Math.max(minTextScale, Math.min(maxTextScale, SystemTheme.textScale))
    function px(size) { return Math.round(size * textScale); }

    // The device asks for more contrast (iOS: Increase Contrast), or for things
    // not to be told apart by colour alone (Differentiate Without Colour).
    property bool highContrast: SystemTheme.highContrast
    property bool colourMarks: SystemTheme.differentiateWithoutColour

    readonly property color ink: effectiveDark ? "#F3F2F2" : "#201E1D"
    readonly property color paper: effectiveDark ? "#1A1918" : "#F3F2F2"
    readonly property color surface: effectiveDark ? "#242220" : "#EAE9E9"
    readonly property color divider: effectiveDark
        ? Qt.rgba(1, 1, 1, highContrast ? 0.5 : 0.16)
        : Qt.rgba(0.125, 0.117, 0.113, highContrast ? 0.75 : 0.4)

    // What a switched-off button is drawn in (AppButton.qml): `surface` for the
    // fill, `inkDisabled` for the label and `outline` for the edge, all opaque
    // and none of them faded. Fading a whole button drags its label and its fill
    // towards the page together, so the label of a filled button (the chosen chip,
    // a primary) and the red of a ghost could not be read at any opacity that
    // looked switched off; and a button over the camera picture was faded
    // towards whatever the camera saw. The design holds a disabled label to 3:1
    // although WCAG exempts it (docs/design/system.md, "Measured"): the label is
    // 3.15:1 on `surface` in the light theme and 3.57:1 in the dark, and the edge
    // is 3.41:1 and 3.95:1 on the page (docs/design/tokens.json, "disabled").
    // tests/unit/disabled_contrast_test.cpp holds all of it.
    readonly property color inkDisabled: effectiveDark ? "#7A7776" : "#858281"
    readonly property color outline: effectiveDark ? "#7A7776" : "#858281"

    // Secondary/muted text was previously a hardcoded near-black rgba tuple
    // throughout the screens, which read fine on the light paper background
    // but would be near-illegible on the dark one - this derives it from
    // the current ink colour instead, so it inverts correctly in both modes.
    //
    // From 0.45 up it is words, and words are held to 4.5:1 on the page and on a
    // pane, which on the light theme takes 0.7: a lighter value asked for is
    // drawn at that. Below 0.45 it is a wash or a hairline and is left alone.
    function inkMuted(opacity) {
        const alpha = opacity < 0.45 ? opacity : Math.max(opacity, highContrast ? 0.92 : 0.7);
        return Qt.rgba(ink.r, ink.g, ink.b, alpha);
    }

    // The brand red, for shapes and large graphics. Not for words: on the page
    // it is 3.7:1 (docs/design/tokens.json, "accent").
    readonly property color accent: "#EC3013"
    readonly property color accent100: effectiveDark ? "#3A1A14" : "#FFF2EF"
    // Red words and icons, the filled button, and what is written on it, as
    // docs/design/tokens.json has them: each pair 4.5:1 or better, which
    // docs/design/tools/check_tokens.py measures.
    readonly property color accentOnPage: effectiveDark ? "#FF7359" : "#B82009"
    readonly property color accentFill: effectiveDark ? "#FF5A3D" : "#B82009"
    readonly property color accentFillHover: effectiveDark ? "#FF6B50" : "#A51903"
    readonly property color accentFillPress: effectiveDark ? "#FF7D65" : "#9E1702"
    readonly property color accentInk: effectiveDark ? "#1A1918" : "#FFFFFF"

    readonly property color detected: effectiveDark ? "#5ABDBA" : "#286F6D"
    readonly property color warning: effectiveDark ? "#E0A030" : "#8A5800"

    readonly property color neutral200: effectiveDark ? "#2A2827" : "#EAE7E7"
    readonly property color neutral400: effectiveDark ? "#8C8888" : "#BAB6B6"
    readonly property color neutral500: "#9B9797"
    readonly property color neutral600: effectiveDark ? "#BAB6B6" : "#7D7979"
    readonly property color neutral900: effectiveDark ? "#EAE7E7" : "#2D2B2B"

    // Cube sticker colours represent a real, physical cube - they stay the
    // same regardless of the app's own light/dark chrome.
    readonly property color faceU: "#F2F0EC"
    readonly property color faceD: "#F0C94A"
    readonly property color faceF: "#3A9D5D"
    readonly property color faceB: "#2F6FAE"
    readonly property color faceL: "#DF7A2B"
    readonly property color faceR: "#D1372A"

    // The face. Archivo is the Latin one. Japanese and Chinese share code
    // points and not shapes, so for them the family is chosen by the app's
    // language and not left to glyph fallback, which draws Chinese in
    // Japanese forms (or the reverse) and sets one line in two faces at two
    // weights. QML's font has no fallback list, so the first of the
    // language's own families that is installed is named here. Which families
    // those are is the platform's to say (PlatformFacts, from
    // interfaces/platform_info.hpp: the system faces on a desktop or phone,
    // the bundled Noto Sans JP and SC in the browser). Qt.uiLanguage is the
    // language the manager installed: "ja_JP", "zh_CN".
    // docs/design/platforms.md, "Fonts".
    //
    // The first installed family for `code` ("ja" or "zh"), or "" when the
    // machine has none.
    function systemCjkFamily(code) {
        const wanted = code === "ja" ? PlatformFacts.japaneseFaces : PlatformFacts.chineseFaces;
        const installed = Qt.fontFamilies();
        for (let i = 0; i < wanted.length; ++i) {
            if (installed.indexOf(wanted[i]) >= 0)
                return wanted[i];
        }
        return "";
    }
    readonly property string fontHeading: {
        const code = Qt.uiLanguage.split(/[-_]/)[0].toLowerCase();
        if (code === "ja" || code === "zh")
            return systemCjkFamily(code) || "Archivo";
        return "Archivo";
    }
    readonly property string fontMono: "IBM Plex Mono"

    readonly property real space1: 4
    readonly property real space2: 8
    readonly property real space3: 12
    readonly property real space4: 16
    readonly property real space6: 24
    readonly property real space8: 32

    readonly property int wideBreakpoint: 720
}
