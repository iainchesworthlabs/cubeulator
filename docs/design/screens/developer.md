# Developer

> [!NOTE]
> **Status:** Built (`DeveloperScreen.qml`). This design did not have the
> screen: it was added with the switch for the Tracy profiler, and follows the
> one in the family's other games.

Lane: experience.

For the people who work on the app: whether the Tracy profiler runs, where to
connect, and whether the next start waits for that
([Profiling](../../profiling.md)).

Entered from: the **Developer** row of [About](about.md), which is there once
the version has been pressed five times, and always in a build that profiles by
default (a Debug build and the profiling presets). Nothing on About hints at
it. The row stays until the app is closed.

## Layout

As About: one scrolling column, at most 640 wide, under a top bar of back and
the title.

## Parts

| part | component | string | objectName |
|---|---|---|---|
| Back | ghost button | `common.back` | `developer.back` |
| Title | top bar title | `developer.title` | `developer.title` |
| Profile with Tracy | switch. Starts the profiler at once, and with the app from then on. Off is from the next start, because Tracy cannot stop in a running app | `developer.profiler` | `developer.profiler` |
| Status | a line, always. Off: what the switch is for (`.note.local` on a computer, `.note.network` on an iPhone or an iPad). Running: the address, or that Tracy is connected, or that the device is on no network. Turned off while running: that it stops when the app is closed, in the caution colour | `developer.profiler.note.*`, `developer.profiler.listening`, `developer.profiler.connected`, `developer.profiler.offline`, `developer.profiler.stopping` | `developer.profilerStatus` |
| Wait for Tracy | switch. For the next start only: it starts the profiler whatever the switch above says, waits for a connection, and is off again | `developer.wait` | `developer.wait` |
| Its note | a line, always | `developer.wait.note` | `developer.waitNote` |
| No profiler | a line in place of all the above, in a build with no Tracy client: Android's and the browser's | `developer.none` | `developer.none` |

## Leaving

- Back, and Esc: to `about.default`.
