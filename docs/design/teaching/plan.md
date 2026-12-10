# Teaching mode: build plan

> [!NOTE]
> **The scaffold (P0) is built, 2026-12-10; wave 1 is next.** Built by several
> agents, on this Windows machine, with GitHub CI used once at the end.

What is being built: [README.md](README.md) and [lessons.md](lessons.md).

## How the work flows

```text
develop ──> feature/teaching-mode  (local only; the coordinator's)
               │        ▲
               │        └── merge, one package at a time, then the gate
               └──> agent/teach-p1-engine, agent/teach-p2-cards, ...
                       (one branch and one worktree per package)

when everything is in:  feature/teaching-mode ──one push, one PR──> develop ──> 1.0.0
```

- **Integration branch:** `feature/teaching-mode`, in
  `C:\Repos\wt\Cubeulator-teach`, started from `develop` at `5bb9ba5`.
- **Coordinator:** one session. It alone writes to the integration branch.
- **Package:** branch `agent/teach-<id>-<slug>` from the integration branch, in
  its own worktree `C:\Repos\wt\Cubeulator-teach-<id>`, with its own build tree
  ([sharing the machine](#checks)).
- **At most four packages at once.**
- **Nothing is pushed** until the end.

## Start with these

1. **iPad support.** **Done:** merged into the integration branch with
   `develop` in `d267d5e`, before P0. (`develop` on its own is iPhone-only.)
2. **Open pull requests** (#330 App Store, #332 site, #333 look-alike sides):
   merge `origin/develop` into the integration branch as each lands. #333
   changes the scan code that P7 and P8 build on.

## Packages

### Wave 0: alone

**P0. Scaffold.** **Done.** Everything that two packages would otherwise both
edit, done once.

- A **Learn** button on Home, in both layouts; the routes in `AppState.qml` and
  `Main.qml`.
- A stub for every new screen, controller, library source and test, already in
  the build. Each package's folders list their own files, so a package adds
  files without editing a shared `CMakeLists.txt`.
- The headers below, with stub bodies, and every controller made and known to
  QML.
- A scan a lesson asks for no longer goes to the solver, and the camera runs on
  the lesson screen too.
- All the English strings from `lessons.md` into `../strings.json`.
- Proved the commands under [Checks](#checks) and corrected them.

*Done when* the full local gate passes and Learn opens an empty path.

### Wave 1: in parallel, after P0

| id | package | owns | done when |
|---|---|---|---|
| **P1** | Teaching engine, 3x3 and 2x2 | `src/lib/**/teach/`, `tests/unit/teach/` ([map](#who-owns-what)) | On 10,000 scrambles per course, following `next_step` lesson by lesson solves every cube; no lesson undoes an earlier one; after lesson 2 only the taught patterns and top turns are used; every drill can be solved |
| **P2** | Learner records and the three ways in (iPhone, iPad, web) | learner reader/writer and its fuzz harness, `LearnerStore`, the who's-learning screens, device kind in `src/app/platform/` | Progress survives a restart, **in the browser too**; each way in has a QML test |
| **P3** | Path and lesson screens, narrow and wide | path and lesson QML, `LearnController` | Every control pressed by a system test; both layouts match the design; works against P1's stubs |
| **P4** | Drawings and the twelve card pictures | `src/app/qt/learn/art/` | The maintainer has approved them |
| **P5** | Read aloud | `ReadAloud` and its platform versions, the Qt speech module in the build, third-party notices | Speaks on Windows; the button hides where there is no voice |
| **P6** | The on-screen cube you can turn | `TurnableCube.qml` | Swipe, keys and screen reader all turn it |
| **P7** | Trial: checking from only some sides | a spike and a note in `docs/investigations/` | Measured on real recordings; says **use it** or **always scan all six** |

Start P1, P2, P3 and P4 first. P5, P6 and P7 take slots as they free up.
**P1 to P10 are merged** (2026-12-10), and the maintainer has approved
P4's art. P7's answer is **always scan all six**
([the note](../../investigations/2026-12-10-teach-partial-check.md)). It also
found that today's scan never finishes on a solved 2x2, which P8 has to fix: see
the note's "What the check should do". The change to the shared scanner that it
needs is allowed to P8.

The engine is written: `teach.hpp` says how it behaves. The screens must hold
the cube as both `Step.up` and `Step.front` say; ask `next_step` again only when
all of a step's turns are made; and when an earlier lesson is undone it gives the
repair step, so "take me there" is following `next_step` while `check` says
`EarlierBroken`.

### Wave 2: after P1 and P3

| id | package | also needs | done when |
|---|---|---|---|
| **P8** | Check my cube | P7 | All four answers reachable in tests with the fake camera |
| **P9** | Help in three layers, with Show me followed by the camera | | A learner can finish both courses on Show me alone |
| **P10** | Practise this, and coming back (warm up, take me there, on-screen) | P6 | Drills work on screen and on a real cube (the two Twist lessons on screen only, L15); leaving loses nothing. `TurnableCube` is always yellow up and green in front, so a 2x2 drill needs it to hold the cube as `Step.up` and `Step.front` say: P10 may change it |

### Wave 3: finishing

| id | package | done when |
|---|---|---|
| **P11** | Translations into the other eight languages. Needs the maintainer's OK on the English | The i18n tests pass; right-to-left screens checked |
| **P12** | Accessibility pass, tour tests, user guide, privacy page, one changelog fragment, update `../brief.md`; find out why the "family's device" system test can take 975 s on a busy disk, near its shard's limit; likely bug, seen by reading only: `LessonHelp::cubeScanned` marks the colours fresh even when Check has already closed the camera (`colours_fresh_` should be `parts_.camera.use() != LessonCamera::Off`); `LessonHelp::takeMeThere()` is now unused | The gate passes |
| **P13** | Release candidate | The maintainer has learned a step from it with a real cube, ideally watching someone new; then the one pull request |

## Interfaces

P0 wrote these, with stub bodies, so that packages can be built against each
other before any of them is finished. A package that needs one changed asks the
coordinator.

### The library

The engine is `cube/teach/teach.hpp`; the learner records are
`cube/learner/learner.hpp`, in a folder of their own so that P1 and P2 share
none. Both are `namespace cube::teach`.

```cpp
namespace cube::teach {

// cube/teach/teach.hpp
enum class CourseId : std::uint8_t { Cube3, Cube2 };
enum class LessonId : std::uint8_t {
    Meet3, Daisy, WhiteCross, WhiteCorners, MiddleLayer,
    YellowCross, MatchEdges, PlaceCorners3, TwistCorners3,
    Meet2, WhiteSide2, PlaceCorners2, TwistCorners2,
};
inline constexpr std::size_t kLessonCount = 13;
std::span<const LessonId> lessons_of(CourseId course);   // written
CourseId course_of(LessonId lesson);                     // written
int cube_size(CourseId course);                          // written: 3 or 2

enum class Pattern : std::uint8_t { Lift, SlideRight, SlideLeft, Door, Fish, Chase, Twist };

struct Report {
    enum class Verdict : std::uint8_t { Done, Nearly, EarlierBroken };
    Verdict verdict;
    LessonId first_undone;              // the lesson itself when Nearly
    int pieces_left;
    std::vector<std::size_t> facelets;  // to light up
    bool misplaced;                     // a piece has to come out before it goes back
    bool turned_whole_cube;             // the Twist lesson's slip; the verdict is Nearly
};
Result<Report> check(const nxn::NCube& cube, LessonId lesson);

struct Step {
    std::vector<std::size_t> piece;     // the piece to work on
    std::optional<Pattern> pattern;     // empty for free turns and top turns
    solver::Face front;                 // the side held towards the learner
    std::vector<solver::Move> turns;    // in the cube's own frame, ready to follow
    solver::Face up;                    // the side held on top: often not U on a 2x2
    LessonId lesson;                    // whose method and words this step is
    bool takes_out;                     // this step takes a stuck piece out
    bool turned_whole_cube;             // hold as `up`, `front` say; Twist turns.size() / 4 times
};
Result<Step> next_step(const nxn::NCube& cube, LessonId lesson);

struct Drill {
    nxn::NCube start;
    std::vector<solver::Move> setup_from_solved;
};
Result<Drill> make_drill(LessonId lesson, std::uint32_t seed);

struct Goal {                           // what "done" looks like
    nxn::NCube cube;
    std::vector<std::size_t> facelets;  // the stickers that matter; the rest grey
};
Goal goal(LessonId lesson);

// cube/learner/learner.hpp
inline constexpr std::uint8_t kPictureCount = 12;
inline constexpr std::size_t kNameLimit = 20;
struct Learner {
    std::uint32_t id;
    std::uint8_t picture;               // 0 to 11
    std::string name;                   // may be empty; at most 20 characters
    std::uint32_t ticked;               // one bit per LessonId
    LessonId last;
    bool read_aloud;
};
std::string write_learners(std::span<const Learner> learners);
Result<std::vector<Learner>> read_learners(std::string_view text);

}  // namespace cube::teach
```

### What QML knows

All made in `AppControllers`. The headers say what each member means.

| name | whose | what it offers |
|---|---|---|
| `Learn` | P3 | `deviceKind` (`onePerson`, `family`, `visitor`), `learners`, `learner`, `course`, `cubeSize`, `lessons` (`{lesson, ticked}`), `lesson`, `openLesson(n)`, `tick(n)`; the numbers are `Learn.Daisy` and so on |
| `LearnerStore` | P2 | `deviceKind`, `opensOn` (`path`, `cards`, `lesson`), `learners`, `current`, `add(picture, name)`, `select(id)`, `remove(id)`; in C++, `currentLearner()` and `update()` |
| `ReadAloud` | P5 | `available`, `say(text)`, `stop()`; in C++, `setLanguage()`, already called with the app's language |
| `LessonCheck`, `LessonHelp`, `LessonDrill` | P8, P9, P10 | Nothing yet. Each is made with a `LessonParts`: `learn`, `camera`, `scan`, `solve`, `held` |
| `LessonCamera` | coordinator | `use` (`Off`, `Scan`, `Watch`), `hasCube`; in C++, `cube()` and the `cubeScanned` signal. The cube stays until the learner leaves Learn |
| `LessonSolve`, `LessonHeld` | coordinator | The lessons' own `SolveController` and `HeldCube`. To show turns and have them followed, hand `LessonSolve` a plan (`resumeCube` with a kept `Solution`) and listen to `LessonHeld.moveSeen` |

### Getting about

`AppState`, for every screen and panel:

| call | does |
|---|---|
| `openLearn()` | From Home: the path, Who's learning? or straight into the learner's lesson, as `LearnerStore.opensOn` says |
| `openLearners()`, `openPath()`, `closeLearn()` | Who's learning?, the path, Home |
| `openLesson(n)`, `closeLesson()` | A lesson; back to the path |
| `openLessonPanel(p)`, `closeLessonPanel()` | `"check"`, `"help"`, `"drill"` or `"comeBack"` over the lesson (`lessonPanel` says which). Closing also lets the camera go |
| `useLessonCamera(u)` | `"scan"`, `"watch"` or `""`. Handles the permission screen, and the camera stops by itself when the lesson is left |

Use `useLessonCamera`, never `DirectScan.start()` or `.watch()`: a scan started
any other way goes to the solver and replaces the person's own solve.

### Components

| component | whose | give it |
|---|---|---|
| `CheckPanel`, `HelpPanel`, `DrillPanel` and `ComeBackPanel` | P8, P9, P10, P10 | Nothing: `LessonScreen` loads one over the lesson |
| `LessonArt` | P4 | `drawing`, one of the names listed in the file |
| `LearnerPicture` | P4 | `picture`, 0 to 11 |
| `SpeakButton` | P5 | `words`, and an `objectName`; it hides itself when there is no voice |
| `TurnableCube` | P6 | `size`, `faceletColors`; call `playMove(face, turns)`; signal `turned(face, turns)` |
| `LessonCameraView` | coordinator | Nothing: the camera picture, with the numbers for drawing over it |
| `LessonText.title(n)` | P3 | A lesson's title. The rest of a lesson's words go in the same file |
| `LearnMenu` | P2 | Nothing: it is already in the path's top bar, for Start again, Add a person and choosing a picture |

Three things learned from the code that packages must respect:

- Lessons get **their own `SolveController` and `HeldCube`**. The shared pair
  would overwrite the person's own solve and write it into their history.
- **Files do not survive a reload in the browser.** Learner records go through
  `QSettings` there.
- Their reader lives in `cube::lib`, with a fuzz harness: harnesses cannot link
  Qt.

## Who owns what

A package edits its own rows and nothing else. A folder includes everything in
it, and each has a `files.cmake` listing its files: **add a new file there**.

### Wave 1

| package | owns | what is in it now |
|---|---|---|
| **P1** | `src/lib/include/cube/teach/` | `teach.hpp` (the interface above) |
| | `src/lib/src/teach/` | `files.cmake`, `lessons.cpp` (written), `check.cpp`, `next_step.cpp`, `drill.cpp`, `goal.cpp` (stubs) |
| | `tests/unit/teach/` | `files.cmake`, `teach_test.cpp` |
| **P2** | `src/lib/include/cube/learner/` | `learner.hpp` |
| | `src/lib/src/learner/` | `files.cmake`, `learner.cpp` (stub) |
| | `src/lib/fuzz/fuzz_learners.cpp`, `seeds/learners/`, `regressions/learners/` | The harness; replace the seed once there is a format |
| | `tests/unit/learner/` | `files.cmake`, `learner_test.cpp` |
| | `src/app/qt/learn/cards/` | `files.cmake`, `learner_store.hpp`, `learner_store.cpp` (stub, in memory), `LearnersScreen.qml`, `LearnMenu.qml` (blank) |
| | `tests/learn/cards/` | `files.cmake`, `learner_store_test.cpp`, `cards_system_test.cpp`, `cards_reach.cpp` |
| | Device kind: `src/app/interfaces/platform_info.hpp`, `src/app/platform/*/platform_info_*.cpp`, `tests/unit/platform_facts_test.cpp` | Existing files |
| | `docs/design/screens/learners.md`, the `learners` table in `journey.md` | |
| | strings `learn.cards.*` | |
| **P3** | `src/app/qt/learn/path/` | `files.cmake`, `learn_controller.hpp`, `learn_controller.cpp`, `LearnScreen.qml`, `LessonScreen.qml`, `LessonText.qml` |
| | `tests/learn/path/` | `files.cmake`, `learn_controller_test.cpp`, `path_system_test.cpp`, `path_reach.cpp` |
| | `docs/design/screens/learn.md` and `lesson.md`, the `learn` and `lesson` tables in `journey.md` | |
| | strings `learn.path.*`, `learn.course.*`, `learn.say.*`, `learn.pattern.*`, `learn.lesson.*` | |
| **P4** | `src/app/qt/learn/art/` | `files.cmake`, `LessonArt.qml`, `LearnerPicture.qml` (both blank) |
| | `tests/learn/art/` | `files.cmake`, `art_test.cpp` (empty) |
| **P5** | `src/app/qt/learn/speech/` | `files.cmake` (where TextToSpeech goes), `read_aloud.hpp`, `read_aloud.cpp` (stub), `SpeakButton.qml` |
| | `tests/learn/speech/` | `files.cmake`, `read_aloud_test.cpp`, `speech_system_test.cpp` (empty) |
| | `src/app/platform/*/platform.cmake`, new speech files beside them, `cmake/PlatformContract.cmake`, `docs/platform-isolation.md`, `third_party/notices/`, `docs/licensing.md` | Existing files |
| | strings `learn.speak.*` | |
| **P6** | `src/app/qt/learn/cube/`, and `src/app/qt/Cube3DView.qml` | `files.cmake`, `TurnableCube.qml` (interface only) |
| | `tests/learn/cube/` | `files.cmake`, `turnable_cube_test.cpp`, `cube_system_test.cpp` (empty) |
| | strings `learn.cube.*` | |
| **P7** | `tools/teach_partial_check/` | `files.cmake` (where the spike's program goes) |
| | `docs/investigations/` (its note, and the index) | |

Where wave 1 packages meet, and the coordinator settles it at the merge:

- **P2 and P5** may both need a line in `src/app/platform/ios/platform.cmake` or
  `web/platform.cmake`. The files are P5's; P2 says what it needs. P2 should
  need none if the device kind stays in `platform_info_*.cpp`.
- **P3 and P5:** P3 puts the `SpeakButton` on the lesson
  (`objectName: "lesson.speak"`). It is invisible until P5 gives the device a
  voice, and from then `system.reach` wants it pressed: P5 writes that system
  test, with a voice that makes no sound.
- **P3 and the panels:** P3 puts the buttons on the lesson that call
  `openLessonPanel("check")`, `("help")` and `("drill")`, with **I've done it**.
  Wave 2 then need not touch the lesson screen. A button needs a system test
  that presses it, from the day it is there.
- **P2 and P3:** the path screen is P3's, and what the learners offer from it
  is `LearnMenu`, P2's. P3 keeps the `LearnMenu` in the top bar; P2 fills it,
  and its system test presses what it adds.
- **P3 and P6:** `Cube3DView.qml` is P6's. P3 greys pieces through
  `faceletColors`, which needs no change to it.
- **P1 and P2:** either may need a value in `cube/error.hpp`.
- **P2 and P4:** the twelve card pictures, by number, are: 0 fox, 1 frog,
  2 owl, 3 cat, 4 dog, 5 rabbit, 6 lion, 7 penguin, 8 turtle, 9 whale, 10 bee,
  11 octopus. P4 draws them in that order; P2 names them for screen readers
  (`learn.cards.picture.fox` and so on).

### Wave 2

| package | owns | what is in it now |
|---|---|---|
| **P8** | `src/app/qt/learn/check/` | `files.cmake`, `lesson_check.hpp`, `lesson_check.cpp`, `CheckPanel.qml` (stubs) |
| | `tests/learn/check/` | `files.cmake`, `lesson_check_test.cpp`, `check_system_test.cpp`, `check_reach.cpp` |
| | `docs/design/screens/check.md`, the `check` table in `journey.md` | |
| | strings `learn.check.*` | |
| **P9** | `src/app/qt/learn/help/` | `files.cmake`, `lesson_help.hpp`, `lesson_help.cpp`, `HelpPanel.qml` (stubs) |
| | `tests/learn/help/` | `files.cmake`, `lesson_help_test.cpp`, `help_system_test.cpp`, `help_reach.cpp` |
| | `docs/design/screens/hint.md`, the `hint` table in `journey.md` | |
| | `src/app/qt/controllers/held_cube.*`, if Show me needs more of it | |
| | strings `learn.help.*` | |
| **P10** | `src/app/qt/learn/drill/` | `files.cmake`, `lesson_drill.hpp`, `lesson_drill.cpp`, `DrillPanel.qml`, `ComeBackPanel.qml` (stubs) |
| | `tests/learn/drill/` | `files.cmake`, `lesson_drill_test.cpp`, `drill_system_test.cpp`, `drill_reach.cpp` |
| | `docs/design/screens/drill.md` and `comeback.md`, the `drill` and `comeback` tables in `journey.md` | |
| | strings `learn.drill.*` | |

Where wave 2 packages meet: `ComeBackPanel` is P10's, and P8 and P9 open it
(`openLessonPanel("comeBack")`) when the cube is not far enough along. All
three read the learner's cube from `LessonCamera`. A change to `Learn`,
`LessonScreen` or `LessonCamera` goes through the coordinator.

### The coordinator's

| files | |
|---|---|
| Every `CMakeLists.txt`, `Main.qml`, `AppState.qml`, `controllers/app_controllers.*`, `app_runtime.*` | The wiring |
| `src/app/qt/learn/common/` | `files.cmake`, `lesson_camera.hpp`, `lesson_camera.cpp`, `lesson_parts.hpp`, `LessonCameraView.qml` |
| `tests/learn/common/` | `files.cmake`, `wiring_test.cpp`, `wiring_system_test.cpp` |
| `tests/system/` | The shared sweeps (layout, accessibility, reach) already visit the three new screens; P12 adds them to the tour |
| `tests/i18n/screen_test.cpp` | P11 adds the Learn screens to the languages' layout check |
| Generated: the `.ts` catalogues, `docs/design/content.md`, `prototype/cubeulator-prototype.html` | Regenerated at each merge |
| `docs/design/prototype/src/`, `docs/design/screens/README.md`, `screens/home.md` | |
| `changelog.d/teaching-mode.added.md` | P12 rewrites it for what shipped |

## Sharing files without conflicts

- After P0, only the coordinator edits the `CMakeLists.txt` files, `Main.qml`,
  `AppState.qml` and `controllers/app_controllers.*`.
- A new source, QML or test file goes in the `files.cmake` of its folder.
- `strings.json`: add under your own prefix (`learn.check.*`, `learn.cards.*`),
  at the end of that prefix's block. No plural strings without asking: a test
  counts them. Regenerate the catalogues to test, but **commit only
  `strings.json`**; the coordinator regenerates at merge:

  ```powershell
  python tools/i18n/strings_to_ts.py --write
  ```

  ```powershell
  python docs/design/tools/build.py
  ```

  The other languages show the English until P11: their entries are unfinished,
  which drafts are allowed to be. No test needs changing for that.
- Reach: add your screens and states in your own `tests/learn/<folder>/*_reach.cpp`,
  not in `tests/system/reach.cpp`.

## Checks

These stand in for CI. All of them have been run here, on the scaffold
(2026-12-10).

Each package, once per shell (`$id` is the package). The first line prints
`'vswhere.exe' is not recognized`, which does no harm.

```powershell
& "C:\Program Files\Microsoft Visual Studio\18\Community\Common7\Tools\Launch-VsDevShell.ps1" -Arch amd64 -HostArch amd64 -SkipAutomaticLocation
$id = 'p1'
$bd = "D:/cubeulator-build/teach-$id"          # P2 and P3: C:/cubeulator-build/teach-$id
$qt = 'C:/Repos/common/qt/6.12.0/msvc2022_64'
$env:PATH = "$env:APPDATA\Python\Python314\Scripts;$env:PATH"
$env:ICL_COMMON_INFRA = 'C:\Repos\icl-common-infra'
# vcpkg takes the newest Visual Studio on the machine, which is not always this one.
$env:VCPKG_VISUAL_STUDIO_PATH = 'C:\Program Files\Microsoft Visual Studio\18\Community'
$env:TEMP = $env:TMP = "D:\cubeulator-build\tmp\teach-$id"
# A folder on C: for the few small files the slow tests save over and over.
$appdata = "$env:LOCALAPPDATA\Temp\cubeulator-teach-$id"
New-Item -ItemType Directory -Force $env:TEMP, $appdata | Out-Null
cmake --preset windows-msvc-fastdebug -B $bd -DCMAKE_PREFIX_PATH=$qt "-DVCPKG_INSTALL_OPTIONS=--x-buildtrees-root=D:/cubeulator-build/vcpkg-buildtrees/teach-$id;--x-packages-root=D:/cubeulator-build/vcpkg-packages/teach-$id"
```

**Before handing a package back** (all must pass, after rebasing on the
integration branch):

```powershell
cmake --build $bd --parallel 8
ctest --test-dir $bd -LE system -j 8 -E "the layer about to move is in view" --output-on-failure
$env:CUBEULATOR_DATA_DIR = $appdata
ctest --test-dir $bd -R "the layer about to move is in view" --output-on-failure
Remove-Item Env:CUBEULATOR_DATA_DIR
D:\cubeulator-build\run-system-tests.ps1 -BuildDir $bd -DataDir $appdata
./tools/checks/check_platform_isolation.ps1 -Root $PWD
python docs/design/tools/check_design.py
python tools/ci/precheck.py --base origin/develop
```

- **`D:` is a spinning disk, and the tests that step through a solve save the
  history at every turn.** One of them ("the layer about to move is in view...")
  saves about two thousand times: 13 seconds with its data on `C:`, over twenty
  minutes on `D:` while something else was building. So it runs by itself with
  `CUBEULATOR_DATA_DIR` on `C:`, and so do the system tests, which run one at a
  time. Leave it unset for the parallel run, or every test would share one
  history file.
- A test that fails waiting for something while the machine is busy: run it
  alone (with `CUBEULATOR_DATA_DIR` set) before believing it. Seen so far: "a
  bigger cube whose red and orange were put right is solved with the camera on
  it", and "pressing on before a turn has finished takes both steps".
- The pre-check is run against `origin/develop`, not the integration branch: it
  wants a changelog fragment with any change under `src/`, and the branch's one
  fragment (`changelog.d/teaching-mode.added.md`) counts only from there.
- Without `VCPKG_VISUAL_STUDIO_PATH`, vcpkg picked Visual Studio Build Tools
  while the installer was upgrading it, and the configure failed with "No
  CMAKE_C_COMPILER could be found". The app is built with Community's compiler,
  so its packages should be too.
- How long: a first configure about 80 seconds (the vcpkg packages come from the
  cache), a clean build about 7 minutes, the other tests about 4 minutes, the
  system tests 11 to 17. All of it is slower while another build is running.

**After each merge** the coordinator runs the same on the integration branch.
**After each wave**, also a `windows-msvc-release` build, its tests and the
package check (`docs/building.md`); before P13, one `windows-msvc-debug` run for
AddressSanitizer.

Sharing the machine:

- Configure one build first, to warm the vcpkg cache.
- `C:` is the only solid-state drive, with about 29 GB free. P2 and P3 build in
  `C:\cubeulator-build\`, the rest in `D:\cubeulator-build\`. A build tree is
  about 3 GB: delete it once its package is merged, and stop and say so if `C:`
  has less than 8 GB free.
- Each worktree has its own `TEMP`; some tests use fixed file names there.
- **One system-test run at a time** on the whole machine.
  `D:\cubeulator-build\run-system-tests.ps1` waits its turn, so run the system
  tests only through it. It can wait a long while: run it in the background.

## What cannot be checked here

| check | what that means |
|---|---|
| macOS, iPhone, iPad | Nothing Apple is compiled until the pull request. Read aloud and the iPad layout on a device are unproven until then |
| Linux build, 80% coverage, clang-tidy, fuzzing under UBSan | First seen on the pull request; plan for a round of fixes |
| Dependency review, CodeQL | GitHub only |

The browser build **can** be checked here (Emscripten 5.0.5, built and loaded on
2026-12-10). In a shell that has run the first line of [Checks](#checks):

```powershell
. C:\Repos\common\emsdk-5.0.5\emsdk_env.ps1
$env:QT_ROOT_DIR = 'C:/Repos/common/qt/6.12.0/wasm_multithread'
$host_qt = 'C:/Repos/common/qt/6.12.0/msvc2022_64'
cmake --preset web-emscripten-release -B D:/cubeulator-build/teach-web-$id "-DQT_HOST_PATH=$host_qt" "-DQT_HOST_PATH_CMAKE_DIR=$host_qt/lib/cmake"
cmake --build D:/cubeulator-build/teach-web-$id --parallel 8
```

Serve its `bin` folder with `python -m http.server` and open it on `localhost`.

## To settle before release

Raised by read aloud (P5), none checkable on this machine:

- **App Store:** the app now links Qt Multimedia, which may make an upload
  demand a microphone usage string (inferred, not seen).
- iPhone and iPad: the speech plugin names in `platform/ios/platform.cmake` are
  unconfirmed, and the ring/silent switch may mute speech.
- Linux: the new package dependencies (`libspeechd2`, `libpulse0`) and CI lines
  have not run.
- Android 11 and later wants a `<queries>` entry for speech services in the
  manifest; it is not there.
- Nobody has heard it yet: everything ran at volume zero.

From Check my cube (P8):

- The maintainer's call: the solve scan now leaves mirror images out of a 2x2
  only where it is sure which colour is which
  ([the note](../../investigations/2026-12-10-teach-partial-check.md#since-the-solve-scan-leaves-mirror-images-out)),
  but Check my cube's list still leaves them out always. Under a lamp that trades
  red and orange it can then answer about a cube that is not the one in the hand.
  Giving it the same test means it answers less often in such light.
- Its system tests add about four and a half minutes; watch the shard limits on
  a slow CI runner.

## The one trip to GitHub

When P12 is in and CI is working again: merge `origin/develop` into the
integration branch, push it, and open one pull request as a **draft** (cheap
checks only). Mark it ready for the single full run. Then the usual 1.0.0
release ([releasing](../../releasing.md)), which also needs working CI.

## Brief for every agent

Paste this with the package's section.

> You are building package P_ of Cubeulator's teaching mode. Read `AGENTS.md`,
> then `docs/design/teaching/`. Work only in your own worktree and branch, and
> only in the files your package owns. Do not push, open pull requests or run
> GitHub workflows. Commit with `git commit -s` using the configured git
> identity (do not set `user.email`); the only trailer is `Signed-off-by`.
> Never use `git stash`: it is shared between worktrees. Build and test with the
> commands in `plan.md`, one system-test run at a time. When done: rebase on
> `feature/teaching-mode`, run the checks, and report what passed, what you
> could not check, and anything you changed outside your package. Leave no
> background processes running.
