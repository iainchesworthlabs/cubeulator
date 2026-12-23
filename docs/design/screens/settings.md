# Settings

> [!NOTE]
> **Status in 0.2.0-beta.4:** Partly built, as `SettingsScreen.qml`: the camera
> (a choice, with **Look again**, on desktop and in the browser; the permission
> state and **Allow camera** on phones), the solve method, the theme (the
> device's, light, dark), the language (the device's, then the nine, applied at
> once and kept), **Keep a history of solves** and **Clear history** (which asks
> first), and the **About Cubeulator** row on desktop and in the browser (it
> opens the About screen; there is none on phones), and the **Motion** row
> (Same as this device, Reduced, Full; `appearance/motion`, "system" by default),
> and Esc to go back. Every chip, switch and button is a Tab stop with a name and
> a role, and a choice says whether it is the one that is on. Not built: marks,
> text size, advancing and pace, explanations, notation, sound, vibration, the
> Help row, the language and camera sheets (both are rows of choices in the
> column), and the camera states as notices (the app shows them as plain text,
> and has no `settings.camera.unsupported`). The developer rows (cube
> style, auto-rotate and its speed, the graphics backend, frame rate, a **Test
> turn** button, and the diagnostics switches where the platform has a
> diagnostics folder) are shown in every build, and ask for their words by id
> (`settings.dev.*`).
> What persists today is `language/code`, `appearance/themeMode`,
> `appearance/motion`, `solving/method`, `rendering/graphicsBackend`,
> `developer/profile` and `history/keep`; the cube
> style and auto-rotate are not kept, and the other keys in the persistence
> table below are the design's.

Lane: experience. Replaces `SettingsScreen.qml`.

Every setting changes something a person solving a cube can see, applies
at once, and is still set after a restart. When this was written only two of
them persisted and two did nothing; the two that did nothing have since been
removed.

Entered from: Home; the scan screen's More sheet; the solve screen's
menu; **Open Settings** on History; the macOS application menu. Back
returns to wherever it was opened from, with a scan or solve as it was.

## Layout

**Compact and short.** A top bar: back and the title. One scrolling
column, 24 margin. Sections in the order below, each under an eyebrow.

**Expanded.** Two panes. Leading: the column, at most 640 wide. Trailing:
`surface`, with the decorative cube, so that theme and colour marks can be
seen changing.

## The settings

| section | setting | control | values (default first) | strings | objectName |
|---|---|---|---|---|---|
| Language | Language | list row showing the current choice; opens the list | Same as this device; then the nine | `settings.section.language`, `settings.language.system` | `settings.language` |
| Appearance | Theme | choice | Same as this device, Light, Dark | `settings.section.appearance`, `settings.theme`, `settings.theme.system`, `settings.theme.light`, `settings.theme.dark` | `settings.theme` |
| | Marks on cube colours | switch, with a note | On | `settings.marks`, `settings.marks.note` | `settings.marks` |
| | Text size | choice | Same as this device, Large (1.25), Larger (1.5). Multiplies the system's own setting | `settings.textSize`, `settings.textSize.system`, `settings.textSize.large`, `settings.textSize.larger` | `settings.textSize` |
| | Motion | choice | Same as this device, Reduced, Full | `settings.motion`, `settings.motion.system`, `settings.motion.reduced`, `settings.motion.full` | `settings.motion` |
| Solving | Move to the next turn | choice | When I tap, On a timer | `settings.section.solving`, `settings.advance`, `settings.advance.tap`, `settings.advance.timer` | `settings.advance` |
| | Pace (only when on a timer) | choice | Steady (4 s); Slow (6 s), Quick (2.5 s) | `settings.pace`, `settings.pace.slow`, `settings.pace.steady`, `settings.pace.quick` | `settings.pace` |
| | Explain each stage | switch, with a note | On | `settings.explain`, `settings.explain.note` | `settings.explain` |
| | Show cube notation | switch, with a note | Off | `settings.notation`, `settings.notation.note` | `settings.notation` |
| | Sound | switch | On. Not shown until the sounds exist (`../platforms.md`) | `settings.sound` | `settings.sound` |
| | Vibration | switch | On. Phones only | `settings.haptics` | `settings.haptics` |
| Camera | see states | | | `settings.section.camera` | `settings.camera` |
| History | Keep a history of solves | switch, with a note | On | `settings.section.history`, `settings.history.keep`, `settings.history.note` | `settings.keepHistory` |
| | Clear history | button, secondary. Disabled when there is none, and drawn as every disabled button is (`../system.md`, "Button") | - | `history.clear` | `settings.clearHistory` |
| About | About Cubeulator | list row | - | `settings.section.about`, `settings.about` | `settings.about` |
| | Help | list row | - | `common.help` | `settings.help` |

Other parts: Back (`common.back`, `settings.back`); the title
(`common.settings`, `settings.title`).

**The mark legend.** Directly under **Marks on cube colours**, a row of
the six swatches, each with its colour's name beneath (`colour.*`). It
shows the marks when the switch is on and plain swatches when it is off,
so the switch's effect is seen where it is flipped. A screen reader reads
each as the colour and its mark: "Yellow, ring" (`mark.*`). It is not
interactive. `objectName`: `settings.markLegend`.

**Gone** from the current screen, with reasons:

- *Detect hands with AI* and *Auto-advance between faces* drove
  `ScanSession`, which no screen started and R6 has removed.
- *Cube style*, *Auto-rotate when idle* and its speed, *Graphics backend*
  and *Stats for nerds* change nothing a person solving a cube needs. The
  home cube's idle turn now follows the Motion setting. The rest are in
  the developer section, in developer builds only.

**Language names** are each written in their own language and are never
translated: English, Deutsch, Français, Español, 日本語, 简体中文, עברית,
العربية, יידיש. They are data, not strings. "Same as this device" follows the
system's choice for this app, where the system has one.

**Every change applies at once**, on every screen, without a restart and
without losing a scan or a solve in progress, including language and
direction. A change made by keyboard is announced with its new value.

**Focus** returns to the row that opened a list or a dialog.

## States

### `settings.main`

The column as above. The Camera section shows whichever of the camera
states below applies; they are named separately so that each is tested.

### `settings.language`

The list of languages: a sheet on compact, a centred panel from medium
up. A radio list; the current one has a check. Hebrew, Arabic and Yiddish
names are set right to left within their rows. Choosing one applies it and closes
the list. **Close**, Esc and back close it without changing anything.

Opened from the first-run screen, it returns there.

### `settings.camera-finding`

Desktop: cameras are being listed. The working indicator and
`settings.camera.finding`. Becomes one of the next two by itself.

### `settings.camera-list`

Desktop: one or more cameras. `settings.camera.choose`, then a choice of
the cameras by the names the system gives them, then **Look again**
(`common.lookAgain`, ghost, refresh icon). The choice is remembered by
device id and applies to the next scan; if that camera is absent at the
next start, the first one found is used and nothing is said.

### `settings.camera-none`

Desktop: none found. A caution notice, `settings.camera.none`, with
**Look again**.

### `settings.camera-allowed`

Android, iOS, macOS: access is allowed. A positive notice,
`settings.camera.allowed`, with **Open device settings**
(`common.openDeviceSettings`), which is where access is taken away.

### `settings.camera-refused`

Android, iOS, macOS: access is refused or has not been asked for. A
caution notice, `settings.camera.refused`, with **Allow camera**
(`permission.allow`), which goes to `permission.ask`.

### `settings.camera-unsupported`

This build cannot use this device's camera. A caution notice,
`settings.camera.unsupported`. No button: there is nothing to do.

### `settings.confirm-clear`

The same dialog as `history.confirm-clear`: `history.clear.title`,
`history.clear.body`, **Keep them** (`history.clear.keep`), **Clear**
(`history.clear.confirm`).

### `settings.developer`

Developer builds only; absent from release builds, not hidden. A last
section under `settings.section.developer`:

- a caution notice, `settings.dev.recording`, when the build records
  failed scans;
- the graphics backend as a choice, headed `settings.dev.backend`;
- the cube style (`settings.dev.cubeStyle`), a line under it
  (`settings.dev.cubeStyle.note`) and three choices (`settings.dev.cubeStyle.pbr`,
  `settings.dev.cubeStyle.glow`, `settings.dev.cubeStyle.cel`);
- the cube's motion, which the design did not have: a heading
  (`settings.dev.motion`), a switch (`settings.dev.autoRotate`) and three speeds
  (`settings.pace.slow`, `settings.dev.speed.normal`, `settings.dev.speed.fast`),
  which are switched off while the switch is off: each is drawn as a disabled
  choice (`../system.md`, "Choice"), the one chosen kept apart by its second
  ring, and the row itself is not faded;
- a heading over the graphics backend rows (`settings.dev.rendering`) and, under
  the cube in the wide layout, a button that turns one layer of it at random
  (`settings.dev.testTurn`);
- a switch, `settings.dev.stats`, which puts the frame rate in the corner of the
  window (`settings.dev.fps`);
- the diagnostics channel, which `docs/diagnostics.md` describes and this
  design did not: a switch, `settings.dev.diagnostics`; under it a second
  switch, `settings.dev.diagnosticsFrames`, that only takes effect while
  the first is on; and a button, `settings.dev.diagnosticsSnapshot`. While
  the channel is on every screen shows a strip at its lower left,
  `diagnostics.marker` (or `diagnostics.markerFrames` when camera frames
  are being kept as well), so that it is never silent. In the app these
  rows are offered wherever the platform has a diagnostics folder, which
  is every desktop build and the browser, not only developer builds;
- the Tracy profiler, which `docs/profiling.md` describes and this design did
  not: a switch, `settings.dev.profiler`, that is for the next start. Under it,
  while the app is being profiled, where to connect
  (`settings.dev.profiler.listening`), and, once the switch has been changed,
  a caution line (`settings.dev.profiler.restart`). The rows are offered in every
  build that has a Tracy client: the desktop ones and the iPhone and iPad
  profiling build, not the App Store's and not the browser's.

These strings may stay in English.

### `settings.restart-needed`

Developer builds: a backend other than the running one is chosen. A
caution notice under the choice: `settings.dev.restart`.

## Persistence

Each setting is stored under a stable key and read at start-up before
the first screen is shown, so the app never flashes the wrong theme or
language. The system test "every setting changed and still set after a
restart" walks the table above.

The keys are written in the style ICL Forge and Countdown Solver use,
`group/name` in one `QSettings` store (organisation and application both
`Cubeulator`; `family.md` F2). They are named now because a key renamed
after the first release needs a migration.

| key | setting |
|---|---|
| `language/code` | Language. Absent means "same as this device" |
| `appearance/theme` | Theme |
| `appearance/textSize` | Text size |
| `appearance/motion` | Motion |
| `appearance/marks` | Marks on cube colours |
| `solving/advance`, `solving/pace`, `solving/explain`, `solving/notation`, `solving/sound`, `solving/haptics` | The Solving section |
| `camera/deviceId` | The remembered camera, by the system's device id |
| `history/keep` | Keep a history of solves |
| `firstRun/acknowledgedVersion` | The first-run screen's last version shown; a later version can show it again |
