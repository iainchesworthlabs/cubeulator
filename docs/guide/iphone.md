# The iPhone and iPad build

Cubeulator is not in the App Store yet. Version 1.0 will be a free app there. Until then, the app for iPhone and iPad goes to
**TestFlight**, the beta service of Apple, for testers that the
author invited. You do not download a file and you do not register a device. Install the TestFlight app. The build then
appears in TestFlight.

!!! warning "Read this first"
    - **Invited testers only.** Internal testing is for people that the author added to the App Store Connect team. The
      limit is 100 people. There is no public test link and no external testing. If you are not on the list, use
      [the browser version](web.md), which works on a phone and a tablet, or use a desktop.
    - **iOS 18 or later, or iPadOS 18 or later.**
    - **Still new on the phone.** The app opens and goes to the scan after you allow the camera. Few people used the scan,
      the camera colours and the other views of the 3D cube on a phone until now. Tell us what you see on your first
      scans.

## Install

1. Ask the author to add your Apple ID to the TestFlight test group. An invitation arrives by email.
2. On the iPhone or iPad, install **TestFlight** from the App Store. Sign in with that Apple ID.
3. Open the invitation, or open TestFlight. Tap **Install** next to Cubeulator.
4. Open Cubeulator. The first time you scan, iOS asks if Cubeulator can use the camera. Allow it. If you said no, turn
   on *Camera* in *Settings > Cubeulator*.

If you said no, Cubeulator says *Camera access is off* and offers to open the settings of the device. There you can turn
*Camera* on again. Cubeulator cannot scan without the camera.

A new release appears in TestFlight when Apple finishes the processing, usually within 30 minutes. TestFlight offers the
update. iOS replaces the app and keeps the data of the app. A TestFlight build expires after 90 days. Install a newer
build before then.

## If it does not install

| What happens | Likely cause |
| --- | --- |
| No invitation arrives | Your Apple ID is not in the test group yet. Ask the author, and check the spam folder |
| TestFlight does not list Cubeulator | You did not accept the invitation, or the processing of the build is not finished |
| TestFlight shows "This beta is no longer accepting testers", or shows the build in grey | The build is more than 90 days old. Install a newer build |
| The app does not open on your device | iOS or iPadOS is older than 18 |

## Using it

The screens are the same as on a computer. An iPhone shows the narrow layout and an iPad shows the wide layout. See [Scanning a cube](scan.md) and
[Following the solution](solve.md). Cubeulator asks the camera to lock the exposure and the white balance during a scan. If the camera
cannot do this, Cubeulator says so on the screen.

## Next

[Scan a cube](scan.md), or [learn to solve it yourself](learn.md).
