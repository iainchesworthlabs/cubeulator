// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
pragma Singleton
import QtQuick
import Cubeulator

// Screen-routing state, delegating to real controllers for each phase:
// CameraController/DirectScan own the scan phase, SolveController owns the
// solve phase (moves, stickers, stage progress) via a real
// cube::solver::solve() fed the cube DirectScan read.
QtObject {
    id: state

    property string screen: "launch" // launch | entry | colours | permission | scan | hold | solve | settings | history | about | licences | complete | solution | learners | learn | lesson

    // Camera-access screens exist only for mobile platforms, where the OS
    // requires an explicit in-app permission prompt. Desktop platforms grant
    // camera access via their own OS-level dialog the first time the device
    // is opened (see docs/architecture.md - Spec 00 skeleton), so "Start
    // scan" goes straight to the scan screen there.
    readonly property bool isMobile: PlatformFacts.isMobile

    // Qt::PermissionStatus::Granted - see CameraPermission.hpp.
    readonly property bool cameraGranted: CameraPermission.status === 2

    property string previousScreen: "launch"

    // Kicks off device enumeration immediately at startup rather than
    // waiting for a "grant access" button press: on desktop, beginScan()
    // goes straight to "scan" without ever visiting the permission screen
    // (see isMobile above), so nothing else would trigger it in time for
    // DirectScan.start() to have a selectedDeviceId ready.
    Component.onCompleted: CameraController.refreshDevices()

    // Where the platform hides the cameras until one has been opened (a
    // browser: see PlatformFacts.cameraIdsWithheldUntilUse), the list read at
    // startup only says "a rear camera and a front camera". Read it again once
    // a camera is open, for the real list, which is what the scan screen's
    // switch button steps through. The controller carries the selection over.
    property bool cameraWasRunning: false
    property var cameraListConnections: Connections {
        target: DirectScan
        function onRunningChanged() {
            const running = DirectScan.running;
            if (running && !state.cameraWasRunning && PlatformFacts.cameraIdsWithheldUntilUse)
                CameraController.refreshDevices();
            state.cameraWasRunning = running;
        }
    }

    // Whether the solve screen keeps the camera. It does, to see how the
    // cube is being held; the solve-screen demo (CUBE_SOLVE_DEMO) turns it
    // off, having no scan for the camera to be matched against.
    property bool solveCamera: true

    // Starts/stops the live capture to match the screen shown.
    onScreenChanged: {
        // Going anywhere closes Help, which is over the screen it was opened from.
        helpOpen = false;
        // Looking over a scan ends with leaving the colours screen, however it is left.
        if (screen !== "colours") {
            coloursFromScan = false;
            coloursBackToSolve = false;
        }
        if (screen !== "scan") {
            scanComplete = false;
            completeBeat.stop();
        }
        // The solve is over: the history entry for it is finished, with the
        // time this screen is about to show.
        if (screen === "complete") {
            SolveHistory.finish();
        }
        // A lesson's panel and its camera end with leaving the lesson, except for
        // a visit to Settings or the permission screen, which come back to it.
        if (screen !== "lesson" && screen !== "settings" && screen !== "permission") {
            lessonPanel = "";
            lessonCamera = "";
        }
        if (screen !== "lesson") {
            LessonCamera.stop();
        }
        // Leaving Learn forgets the cube the lessons read: someone else may have
        // had it since.
        if (screen === "launch" || screen === "learners" || screen === "scan") {
            LessonCamera.forget();
        }
        if (screen === "scan") {
            // A scan precedes whatever solve follows, so the camera has
            // something to be matched against again (resumeSolve turned it
            // off, having none).
            // (Every size shows it; only a 3x3's turns are followed from it.)
            solveCamera = true;
            DirectScan.start(CameraController.selectedDeviceId);
        } else if (screen === "solve" && solveCamera) {
            // The camera the scan used stays as it is, exposure and white
            // balance still fixed, so the cube's colours measure what they
            // measured during the scan.
            DirectScan.watch(CameraController.selectedDeviceId);
        } else if (screen === "lesson" && lessonCamera !== "") {
            runLessonCamera();
        } else if (DirectScan.running || DirectScan.starting) {
            DirectScan.stop();
        }
    }

    // A finished scan stays on screen for a beat: long enough to see the
    // sixth side arrive and all six confirmed. The solve starts the moment
    // the scan completes and runs behind that, so the wait is spent looking
    // at the result rather than at a spinner. The solve screen follows when
    // the beat has passed AND the solution is ready, whichever comes later.
    property bool scanComplete: false
    property var directScanConnections: Connections {
        target: DirectScan
        function onScanCompleted() {
            state.scanComplete = true;
            completeBeat.restart();
        }
    }
    property var completeBeat: Timer {
        interval: 1400
        onTriggered: state.showSolutionWhenReady()
    }
    function showSolutionWhenReady() {
        if (scanComplete && !completeBeat.running && !SolveController.isSolving && screen === "scan" && !helpOpen) {
            scanComplete = false;
            screen = "solve";
        }
    }

    // The solve lands on its worker and announces itself through
    // stateChanged; that is one of the two things showSolutionWhenReady
    // waits for.
    property var solveControllerConnections: Connections {
        target: SolveController
        function onStateChanged() {
            state.showSolutionWhenReady();
        }
    }

    readonly property int scanned: DirectScan.sidesRead

    // Thin passthrough so CompleteScreen.qml's move-count readout doesn't
    // need its own SolveController binding.
    readonly property int moveCount: SolveController.totalMoves

    property int elapsedSeconds: 0

    property var clockTimer: Timer {
        interval: 1000; repeat: true
        running: (state.screen === "scan" || state.screen === "solve") && !state.helpOpen
        onTriggered: state.elapsedSeconds += 1
    }

    // The clock the history entry takes its time from: what the complete
    // screen shows is what the history lists.
    property var historyClock: Binding {
        target: SolveHistory
        property: "elapsedSeconds"
        value: state.elapsedSeconds
    }

    // A duration as minutes and seconds, "12:40": the complete screen's form,
    // and the history's.
    function durationLabel(seconds) {
        var m = Math.floor(seconds / 60);
        var s = seconds % 60;
        return (m < 10 ? "0" + m : m) + ":" + (s < 10 ? "0" + s : s);
    }

    function elapsedLabel() {
        return durationLabel(state.elapsedSeconds);
    }

    function goLaunch() { screen = "launch"; }
    function requestPermission() { screen = "permission"; }

    function openSettings() {
        helpOpen = false;
        previousScreen = screen;
        screen = "settings";
    }

    function closeSettings() {
        screen = previousScreen;
    }

    // The list of solves kept on this device. Entered from Home; back goes
    // there. (Settings opened from it comes back to it: openSettings keeps
    // where it was opened from.)
    function openHistory() {
        screen = "history";
    }

    function closeHistory() {
        screen = "launch";
    }

    // About, and the notices under it (docs/design/screens/about.md, licences.md).
    // About is entered from Settings and from the macOS menu; back goes to where
    // it was opened from, wherever it was. Licences is a level under it.
    property string aboutFrom: "settings"

    // The screens it is safe to leave for About and come back to: not mid-scan
    // or mid-solve, where leaving would throw the person's place away.
    readonly property bool canOpenAbout: screen === "launch" || screen === "settings"
        || screen === "history" || screen === "complete" || screen === "about" || screen === "licences"
        || screen === "developer"
        || screen === "learners" || screen === "learn"

    function openAbout() {
        if (!canOpenAbout)
            return;
        helpOpen = false;
        if (screen !== "about" && screen !== "licences" && screen !== "developer")
            aboutFrom = screen;
        screen = "about";
    }

    function closeAbout() {
        screen = aboutFrom;
    }

    function openLicences() {
        screen = "licences";
    }

    function closeLicences() {
        screen = "about";
    }

    // Help (docs/design/screens/help.md). It is laid over the screen it is opened
    // from and does not replace it (Main.qml), so that a scan, a solve or the
    // colours typed so far are there, as they were, when it is closed.
    // `helpTopic` is the topic it opens at, and "" is the list of topics. Back
    // from a topic opened that way closes Help; from the list, it is the list.
    property bool helpOpen: false
    property string helpTopic: ""

    function openHelp(topic) {
        helpTopic = topic === undefined ? "" : topic;
        helpOpen = true;
    }

    // F1 and the menu: the topic about the screen on show, where there is one.
    function openHelpHere() {
        switch (screen) {
        case "scan": openHelp("scanning"); break;
        case "colours": openHelp("entering"); break;
        case "hold":
        case "solve": openHelp("holding"); break;
        default: openHelp(); break;
        }
    }

    function closeHelp() {
        helpOpen = false;
    }

    // A scan that finished while Help was up waits for it.
    onHelpOpenChanged: {
        if (!helpOpen)
            showSolutionWhenReady();
    }

    // Developer, the other level under About (docs/design/screens/developer.md).
    // About lists it once its version has been pressed five times, until the app
    // is closed, and always in a build that profiles by default.
    property int versionPresses: 0
    readonly property bool developerListed: ProfilerSwitch.listed || versionPresses >= 5

    function openDeveloper() {
        screen = "developer";
    }

    function closeDeveloper() {
        screen = "about";
    }

    // Carries on the unfinished solve the history holds, from the turn it was
    // left at. The cube is solved again with the method it was started with
    // (which becomes the method from now on, as choosing it on the solve
    // screen would), and the clock carries on from the time it had. There is no
    // scan this session for the camera to be matched against, so the solve
    // screen keeps it off, as the solve demo does. How to hold the cube, and whether
    // it still matches, is asked first (HoldScreen.qml), and the clock waits for the
    // answer. False if there is nothing that can be carried on under that id.
    function resumeSolve(id) {
        var entry = SolveHistory.entry(id);
        if (!entry.carryOn) {
            return false;
        }
        SettingsState.solveMethod = entry.method;
        if (!SolveHistory.resume(id)) {
            return false;
        }
        elapsedSeconds = entry.seconds;
        solveCamera = false;
        screen = "hold";
        return true;
    }

    // The cube in the hand is the one on the hold screen, or near enough: on to the
    // turn it was left at.
    function startResumed() {
        screen = "solve";
    }

    // The size chosen on the entry screen, kept while the screens for it come and
    // go: going back from the colours to the entry screen finds the size as it was.
    property int entrySize: 3

    // A cube the camera does not read: another size, or a cube typed in as the
    // scramble that mixed it up. Entered from Home; back goes there.
    function openEntry() {
        screen = "entry";
    }

    function closeEntry() {
        screen = "launch";
    }

    // The cube typed in a colour at a time, at the size chosen on the entry
    // screen. Back goes to the entry screen.
    function openColours(size) {
        coloursFromScan = false;
        ColourEntry.begin(size);
        screen = "colours";
    }

    // Whether the colours screen is looking over what the camera read (and not a
    // cube typed in from nothing): back from it goes to the camera again.
    property bool coloursFromScan: false

    // Looks over what the scan read, to put right what it misread: the cube it
    // made, or the six sides that made none. The camera stops, as it does leaving
    // the scan screen for any other. False, and nothing changes, when the scan has
    // nothing to show yet.
    function reviewScan() {
        if (!ColourEntry.beginFromScan()) {
            return false;
        }
        coloursFromScan = true;
        screen = "colours";
        return true;
    }

    // The same, from the solve screen, for a cube the camera read as a cube and read
    // wrong. The solution is still there and untouched, so back from the colours is the
    // solve screen as it was (from the scan screen it is a new scan), and only Scan
    // again starts over. Solving the corrected colours is a new solve either way
    // (solveColours).
    function reviewScanFromSolve() {
        if (!reviewScan()) {
            return false;
        }
        // After the screen has changed, which clears it.
        coloursBackToSolve = true;
        return true;
    }

    // Whether back from the colours screen, looking over a scan, is the solve
    // screen it was opened from (and not a new scan).
    property bool coloursBackToSolve: false

    function closeColours() {
        if (coloursFromScan) {
            var backToSolve = coloursBackToSolve;
            coloursFromScan = false;
            if (backToSolve) {
                screen = "solve";
            } else {
                beginScanAtSize(ColourEntry.size);
            }
        } else {
            screen = "entry";
        }
    }

    // Solves the cube on the colours screen, once it is a valid one, and shows the solve
    // screen. A cube typed in has no camera for it to be matched against. One the camera
    // read and a person put right keeps it: the camera is on that cube, and the scan has
    // been told which colours are which now (result.camera: ColourEntry.solve), so the
    // preview stays and the cube in the hand is still followed.
    function solveColours() {
        var result = ColourEntry.solve();
        if (result.ok) {
            coloursFromScan = false;
            solveCamera = result.camera === true;
            elapsedSeconds = 0;
            screen = "solve";
        }
        return result;
    }

    // Solves the cube that `scramble` (cubing notation) makes of a solved cube
    // of `size`, and shows the solve screen when it has started: there is no
    // camera for it to be matched against, so the solve screen keeps it off. Says
    // what is wrong with the scramble, if anything is, and then leaves the screen as
    // it is (see SolveController.solveScramble for the answer).
    function solveScramble(size, scramble) {
        var result = SolveController.solveScramble(size, scramble);
        if (result.ok) {
            solveCamera = false;
            elapsedSeconds = 0;
            screen = "solve";
        }
        return result;
    }

    // What the permission screen is asking for: "" is a scan to solve, "lesson"
    // the camera on a lesson, which it goes back to.
    property string permissionFor: ""

    // `size` is the cube's, 3 unless a screen says (DirectScan.size; a developer's
    // CUBE_SCAN_SIZE changes what "unless" is).
    function beginScan(size) {
        if (size === undefined) {
            DirectScan.useDefaultSize();
        } else {
            DirectScan.size = size;
        }
        if (cameraGranted || !isMobile) {
            elapsedSeconds = 0;
            screen = "scan";
        } else {
            permissionFor = "";
            screen = "permission";
        }
    }

    // A scan of a cube of `size` that is already known: a 3x3 is found as it always was
    // (its size is still looked for), any other size is the one asked for.
    function beginScanAtSize(size) {
        beginScan(size === 3 ? undefined : size);
    }

    // Called once CameraPermission reports Granted while the permission
    // screen is up (see its Connections block) - moves on to scanning the
    // same way beginScan() does when permission was already granted, or back
    // to the lesson that asked.
    function proceedToScan() {
        if (permissionFor === "lesson") {
            permissionFor = "";
            lessonCamera = lessonCameraWanted;
            screen = "lesson";
            return;
        }
        elapsedSeconds = 0;
        screen = "scan";
    }

    // "Not now" on the permission screen: home, or back to the lesson.
    function declinePermission() {
        if (permissionFor === "lesson") {
            permissionFor = "";
            screen = "lesson";
            return;
        }
        goLaunch();
    }

    function restart() {
        elapsedSeconds = 0;
        screen = "launch";
    }

    function scanAnother() {
        elapsedSeconds = 0;
        screen = "scan";
    }

    // The solution screen reviews a solve turn by turn. It is opened for the
    // solve just finished (SolveController), or for any object shaped like it
    // (SolutionScreen.qml lists the shape) - the history's entry for a solve
    // from another day. `subtitle` is a second line under its title, the
    // date. Back goes to the screen it was opened from.
    property var solutionSource: SolveController
    property string solutionSubtitle: ""
    property string solutionBack: "complete"

    function openSolution(source, subtitle) {
        solutionSource = source === undefined ? SolveController : source;
        solutionSubtitle = subtitle === undefined ? "" : subtitle;
        // Settings opened from the review comes back to it, and a review
        // opened from there must not make itself the way back.
        if (screen !== "settings")
            solutionBack = screen;
        screen = "solution";
    }

    function closeSolution() {
        screen = solutionBack;
    }

    // Part-way through a solve the cube and the solution no longer agree:
    // read the cube again as it now is and solve it from there. The same
    // solve as far as the clock is concerned, so the time keeps running.
    //
    // At the size of the cube being solved, chosen and not found: it is known, and
    // finding it again from a cube that is half unsolved is a guess that need not
    // be made (the scan screen's Auto is still there to ask for it). DirectScan.size
    // may hold anything by now - the size of the scan before, or one found from a
    // cube that has since been replaced - so it is set before the screen changes:
    // the screen starting the camera reads it.
    function rescan() {
        DirectScan.size = SolveController.size;
        if (cameraGranted || !isMobile) {
            screen = "scan";
        } else {
            permissionFor = "";
            screen = "permission";
        }
    }

    // ---- Learn (docs/design/teaching) ----------------------------------------

    // The panel up over the lesson: "" (the lesson itself), "check", "help",
    // "drill" or "comeBack". Kept here, not on the screen, so that it is still
    // up after a visit to Settings or the permission screen.
    property string lessonPanel: ""
    // What the camera is doing for the lesson: "" (nothing), "scan" or "watch".
    // Set through useLessonCamera.
    property string lessonCamera: ""
    property string lessonCameraWanted: ""

    // Learn, from Home. What shows first is for the learners to say, by whose
    // device this is and who has used it (docs/design/teaching/README.md,
    // "Finding your place, by device").
    function openLearn() {
        if (LearnerStore.opensOn === "cards")
            openLearners();
        else if (LearnerStore.opensOn === "lesson")
            openLesson(LearnerStore.current.last);
        else
            openPath();
    }

    function openLearners() {
        screen = "learners";
    }

    function openPath() {
        screen = "learn";
    }

    function closeLearn() {
        screen = "launch";
    }

    // Opens a lesson (a Learn.Lesson). Nothing happens for a number that is none.
    function openLesson(lesson) {
        if (!Learn.openLesson(lesson))
            return;
        closeLessonPanel();
        screen = "lesson";
    }

    // Back from a lesson is the path.
    function closeLesson() {
        screen = "learn";
    }

    function openLessonPanel(panel) {
        lessonPanel = panel;
    }

    // Closes the panel, and the camera with it.
    function closeLessonPanel() {
        useLessonCamera("");
        lessonPanel = "";
    }

    // Asks for the camera on the lesson on show: "scan" to read the learner's
    // cube (LessonCamera says when it has), "watch" to follow their turns
    // (LessonHeld), "" to let it go. Where the platform asks permission first,
    // the permission screen comes in between and comes back.
    function useLessonCamera(use) {
        if (screen !== "lesson")
            return;
        if (use !== "" && isMobile && !cameraGranted) {
            lessonCameraWanted = use;
            permissionFor = "lesson";
            screen = "permission";
            return;
        }
        lessonCamera = use;
        runLessonCamera();
    }

    function runLessonCamera() {
        if (lessonCamera === "scan")
            LessonCamera.scan(CameraController.selectedDeviceId, Learn.cubeSize);
        else if (lessonCamera === "watch")
            LessonCamera.watch(CameraController.selectedDeviceId);
        else
            LessonCamera.stop();
    }
}
