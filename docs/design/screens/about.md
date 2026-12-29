# About

> [!NOTE]
> **Status in 0.2.0-beta.4:** Built in part (`AboutScreen.qml`, since
> 0.2.0-beta.1; it replaced a small dialog). It is reached from the **About
> Cubeulator** row in Settings and from the macOS menu bar (in the Help menu,
> not yet run on a Mac), not over a scan or a solve. It has the name, the
> version (selectable), the three paragraphs, the no-warranty line, the **Licences** and **Source
> code** rows and the small print, and Esc goes back. Since 1.1.0 it has the build line with
> **Copy**, and **Copy details** (its row reads *Copy data for a fault report*).
> Not built: the icon and the **Privacy** row (there is no Privacy screen). It is
> reached from Settings on every platform, a phone
> included (the iPhone has no menu bar); it was missing from Settings on phones
> in 0.2.0-beta.4 and earlier.

Lane: experience. New (E3b). When this was written the app had no about box.

What the app is, which version, who made it, under what licence, and the
way to the notices and the privacy statement.

Entered from: **Settings > About Cubeulator** on every platform; the
application menu on macOS (`../platforms.md`).

## Layout

One scrolling column at every size, 24 margin, at most 640 wide, centred
from medium up. A top bar: back and the title.

1. The lock-up: the icon at 72 px, then the name in `title` with the
   version beneath it in the mono face, and under that the build line with
   its **Copy** button.
2. Three short paragraphs: what it is; who made it; the licence, in
   `inkSecondary`.
3. Four list rows: Licences, Privacy, Source code, Copy details.
4. One line of small print.

## Parts

| part | component | string | objectName |
|---|---|---|---|
| Back | icon button | `common.back` | `about.back` |
| Title | top bar title | `about.title` | `about.title` |
| Icon | The app icon (`../identity/`). Decorative | - | `about.icon` |
| Name | `title`, heading level 1. Never translated | `app.name` | `about.name` |
| Version | `numeral`, `inkSecondary`. From the build, the same string the installer and the store show | `about.version` | `about.version` |
| What | `body` | `about.what` | `about.what` |
| Author | `body` | `about.author` | `about.author` |
| Licence | `body`, `inkSecondary` | `about.licence.binary` | `about.licence` |
| No warranty | `body`, `inkSecondary`. The notice the GPL asks for (`../../licensing.md`, 7.1) | `about.warranty` | `about.warranty` |
| Licences | list row | `about.licences` | `about.licences` |
| Privacy | list row | `about.privacy` | `about.privacy` |
| Source code | list row; its value is the address, shown in full so that it can be read and typed. Role: link | `about.source` | `about.source` |
| Developer | list row, only after the version has been pressed five times (and always in a build that profiles by default). A screen reader is told that it has appeared | `developer.title` | `about.developer`, `about.announcement` |
| Small print | `small`, `inkSecondary` | `about.trademark` | `about.trademark` |
| Build line | `numeral`, `inkSecondary`. Platform and the first eight characters of the source revision, from the build (`AboutInfo.buildPlatform` and `buildRevision`); `+dirty` is appended in developer builds only | `about.build` | `about.build` |
| Copy | ghost button beside the build line. Copies the version and the build line as one line, `cubeulator 1.0.0 · windows-x64 · built from a1b2c3d4`. Its label becomes `about.copied` for two seconds | `about.copyBuild`, `about.copied` | `about.copyBuild` |
| Copy details | list row with a note beneath it. Copies the block below. Its note is shown under the row; the row's label becomes `about.copied` for two seconds | `about.copyDetails`, `about.copyDetails.note`, `about.copied` | `about.copyDetails` |

The version and the build line can be selected, and copied with **Copy**,
for bug reports: selecting text by touch is awkward on a phone.

**What Copy details holds** (`family.md` F7, decision D6). Text only:

- the version line, and the full `version_details()` block;
- the operating system and its version, and the CPU architecture;
- the Qt version the app runs on and was built against, and the graphics
  backend;
- whether a camera was found and which capture backend is in use;
- the app's language, theme, text size and motion setting;
- the window size and the display's pixel ratio.

It never holds a picture, a colour read from a cube, a camera's name, a
file path, or anything about the person. The note under the row says so,
and that sentence must stay true of every build.

Cubeulator is under the GPL, which obliges it to say where the source is.
The **Source code** row is that statement, so it is on this screen and
not a level down.

## States

### `about.default`

- **Licences**: to `licences.list`.
- **Privacy**: to `privacy.default`.
- **Source code**: opens the address in the system's browser. This is the
  only place the app hands off to the internet, and it does so only when
  pressed.
- **The version**, pressed five times by touch, a mouse, Space or Enter, or a
  screen reader's activate: the **Developer** row appears. Nothing on the screen
  hints at it. The row goes when the app is closed.
- **Developer**: to [`developer.default`](developer.md).
- Back: to where it was opened from.

There is one state. With no network the screen is the same; the browser
is the one that will say so.
