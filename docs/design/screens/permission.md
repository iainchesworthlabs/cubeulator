# Permission

> [!NOTE]
> **Status in 0.2.0-beta.4:** Partly built, as `PermissionScreen.qml`, and shown
> on phones only: the title, the body and the three reassurances
> (`permission.point1` to `permission.point3`), **Let the app use the camera** (**Try again**
> after a refusal), **Open device settings** (after a refusal) and **Not now**,
> named `permission.enable`, `permission.openSettings` and `permission.notNow`.
> Once access is allowed it goes on to the scan by itself. Esc is **Not now**.
> The screen is a pane named by its title, and a refusal is announced. Not
> built: the back control, **Enter colours by hand**, a separate **Ask again**, the caution
> icon, and macOS: `AppState.beginScan()` skips this screen on every desktop
> system, macOS included, and in the browser, where the browser asks. On an
> iPhone the screen leads to the scan (0.2.0-beta.3 fixed it reading the answer
> the wrong way round); the scan itself has not been tried on a phone by anyone
> but the author. On Android the camera backend is still a stub that finds no
> camera, so allowing it leads to a scan that cannot start.

Lane: experience. Replaces `PermissionScreen.qml`.

Explains why the camera is wanted before the operating system asks, and
gives a way on when the answer is no. Shown only where the system asks per
app: **Android, iOS and macOS**. Windows and Linux never show it; a
blocked camera there is `scan.camera-blocked`.

Entered from: **Scan a cube** on Home or **Scan a different cube** on Complete
when access is not allowed; **Let the app use the camera** in Settings.

## Layout

**Compact.** A top bar with back and no title. One column, 24 margin:

1. A 56 px outlined box with the camera icon (a caution triangle when
   refused).
2. The title.
3. One paragraph.
4. Three reassurances, each a check in `ok` and a sentence. Not shown when
   refused.
5. The actions, full width, pushed to the bottom: the primary first, then
   the others.

**Short.** The same column; it scrolls.

**Expanded.** Two panes. Leading: the column, at most 640 wide, actions
directly under the text. Trailing: `surface` with the decorative cube.

## Parts

| part | component | string | objectName |
|---|---|---|---|
| Back | icon button | `common.back` | `permission.back` |
| Title | `title`, heading level 1 | `permission.title`, `permission.refused.title` | `permission.title` |
| Body | `body` | `permission.body`, `permission.refused.body` | `permission.body` |
| Reassurances | A list of three; each check icon is ignored by screen readers | `permission.point1`, `permission.point2`, `permission.point3` | `permission.points` |
| Let the app use the camera | button, primary, thumb, block | `permission.allow` | `permission.allow` |
| Open device settings | button, primary, thumb, block | `common.openDeviceSettings` | `permission.openSettings` |
| Ask again | button, secondary, block | `permission.askAgain` | `permission.askAgain` |
| Enter colours by hand | button, secondary, block | `common.enterByHand` | `permission.enterByHand` |
| Not now | button, ghost | `permission.notNow` | `permission.notNow` |

`permission.point2` says "The app does not save, upload or share pictures." That
is true of every released build (brief, D7, confirmed 2026-10-13). A
developer build that records failed scans must not show this line; it
shows `settings.dev.recording` in its place.

The system's own prompt is drawn by the device. The only words of ours in
it are the reason, on iOS and macOS: `permission.system.camera`, supplied
through `Info.plist` in every language. Android's prompt takes no reason,
which is why this screen comes first.

The iPhone and iPad build also carries a reason for the microphone,
`permission.system.microphone`. The app never asks for it, so nobody sees
it: the App Store wants it because the library that reads lessons aloud
could record.

It carries a third reason, `permission.system.network`, for the local network. iOS
can ask for that after somebody turns on **Profile with Tracy** on the
[Developer](developer.md) screen, and at no other time.

## States

### `permission.ask`

Camera access has not been asked for, or was refused and the system will
still ask.

- **Let the app use the camera**: the system prompt. If allowed, straight to
  `scan.starting` (or back to Settings if it was opened from there). If
  refused, `permission.refused`.
- **Enter colours by hand**: to `review.empty`.
- **Not now** and back: to where the screen was opened from.

While the system prompt is up the app is inactive beneath it. Nothing on
this screen changes until the answer comes.

### `permission.refused`

Access was refused, or the device does not allow it (a managed device, a
parental control). Qt reports the same thing for both, so the wording
covers both.

- Title `permission.refused.title`; body `permission.refused.body`. The
  box shows the caution triangle. No reassurances.
- **Open device settings** is primary: after a refusal it is the one
  thing sure to work. It opens the system's settings for this app. When
  the app comes back to the front with access allowed, it goes straight
  to `scan.starting`.
- **Ask again**: asks the system once more. Android stops showing its
  prompt after a second refusal and iOS after the first; if nothing
  appears, the screen stays as it is, with the settings button still
  there.
- **Enter colours by hand**: to `review.empty`.
- **Not now** and back: to where the screen was opened from.
- A screen reader is told the new title when the state changes.
