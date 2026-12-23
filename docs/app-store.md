# Releasing to the App Store

How Cubeulator 1.0.0 gets from TestFlight to a free listing on the App Store: what is already in the
repository, the text and answers to type into App Store Connect, and the steps that only the account holder
can do. How the build is signed and uploaded is [iPhone build: signing and releasing](ios-signing.md); the
licence position is in [Licensing](licensing.md) and [`LICENSE-NOTE.md`](https://github.com/iainchesworthlabs/cubeulator/blob/develop/LICENSE-NOTE.md).

## Where it stands

| | State |
| --- | --- |
| Build, signing, upload to TestFlight | Done and in use (`ios-device.yml`, called by `release.yml`) |
| Licence | Decided on 2026-12-09: the app goes to the App Store, free, with the source published |
| iPad | The build is for the iPhone and the iPad. The layout is tested at iPad sizes on a desktop; **nobody has run it on an iPad** |
| Icon | One 1024 px icon from `docs/design/identity/icon.svg`, now a red top with a blue and a green side (it had two white sides). `packaging/make_platform_icons.py --ios-assets` makes the catalogue |
| Privacy manifest | `packaging/ios/PrivacyInfo.xcprivacy`, in the bundle root; `verify_ipa.sh` checks it is there. **Not yet seen by Apple**: the first upload after this change tells whether a reason code is missing |
| Local network text | `NSLocalNetworkUsageDescription`, from `permission.system.network` in `docs/design/strings.json`, in all nine languages. Only the Developer screen's profiler uses the network; `verify_ipa.sh` checks that the text and the profiler are both there ([Profiling](profiling.md#on-an-iphone-or-ipad)) |
| Listing text | Below. It now names Learn (Teaching Mode), which ships in 1.0.0 (decided 2026-12-10). Checked against the ASD-STE100 dictionary, issue 9 (see the note under the description) |
| Screenshots | Seven each for the 6.3-inch iPhone, the 6.9-inch iPhone and the iPad, in `docs/store/screenshots/`, retaken on 2026-12-16 with two for Learn (see [Screenshots](#screenshots)) |
| Header and search images | `docs/store/creative/` (see [Header and search images](#header-and-search-images)) |
| App Store Connect record | Made by the account holder (the *Apps*, **New App** step in [iPhone build: signing and releasing](ios-signing.md)) |

## The listing

Everything here is for the English (U.K.) or English (U.S.) listing; the other localizations are up to the owner
(the app has nine languages, and the listing text can follow them later). Limits are Apple's: name 30
characters, subtitle 30, promotional text 170, description 4000, keywords 100, what's new 4000.

!!! note "No trade marks in the listing"
    Rubik's Cube is a trade mark, and Apple rejects a trade mark in the name, the subtitle or the keywords of
    an app that is not the owner's. The text below says "3×3 cube puzzle" and never "Rubik's". The
    [press page](press.md) is the place that carries the independence note.

| Field | Text |
| --- | --- |
| **Name** (10) | Cubeulator |
| **Subtitle** (27) | Scan. Solve. In your hands. |
| **Promotional text** (166) | Show your cube to the camera. Then do one turn at a time until it is solved. You can also learn to solve the cube, with short lessons. The app is free and has no ads. |
| **Keywords** (99) | cube,puzzle,solver,solve,3x3,2x2,4x4,5x5,scan,camera,speedcube,beginner,CFOP,learn,lessons,tutorial |
| **Primary category** | Utilities (the build's `LSApplicationCategoryType` is already `public.app-category.utilities`) |
| **Secondary category** | Education |
| **Price** | Free, no in-app purchases |
| **Copyright** | 2026 Iain Chesworth |
| **Support URL** | `https://iainchesworthlabs.com/cubeulator/support/` |
| **Marketing URL** | `https://iainchesworthlabs.com/cubeulator/` |
| **Privacy policy URL** | `https://iainchesworthlabs.com/cubeulator/privacy/` |
| **Version** | 1.0.0 |
| **Age rating** | 4+: answer *None* to every question (no violence, no mature content, no web access, no user-generated content, no gambling, no purchases) |

### Description

```text
Cubeulator solves your 3×3 cube puzzle. It shows you each turn, one at a time. You can also learn to solve the cube without the app.

Show the 6 sides of your cube to the camera. Cubeulator reads the colours and makes sure that they are correct. Then it calculates the solution.

A 3D cube on the screen shows the layer to turn. A short instruction tells you the direction. When the camera sees your turn, the app goes to the next turn.

SCAN YOUR CUBE
• Show the 6 sides in all sequences and in all directions.
• Hold the cube on a corner to show 2 or 3 sides at the same time.
• If the camera reads a sticker incorrectly, open “Examine the colours”. Then select the correct colour and tap the sticker.

3 METHODS
• Beginner: you solve one layer after the other, in stages that you can learn. The solution has approximately 100 turns.
• Intermediate: this is the method of fast solvers. The solution has approximately 50 turns.
• Advanced: this method uses the smallest number of turns, approximately 20.
• You can change the method during the solve. The new solution starts from the position of your cube at that time.

DO THE SOLUTION
• The app tells you the function of each stage in easy words.
• The 3D cube turns to agree with the position of your cube.
• If you turn the incorrect side, the app tells you which side.
• After the solve is complete, you can look at the full solution again, one turn at a time.

LEARN TO SOLVE THE CUBE
In Learn, you learn to solve the cube from memory. It is for persons with an age of 8 years or more.
• Short lessons with large pictures show one skill at a time. The first skill is the white cross. The last skill is the top layer.
• There is one course for the 3×3 cube and one for the 2×2 cube.
• Try each skill with your cube. Then tap “Cube check”. The camera looks at your cube and tells you if the skill is done.
• If a skill is not easy, tap “Help”. It shows you the piece, then the procedure, then the correct turns.
• Practice drills and memory tricks help you to learn each skill.
• The app can read a lesson to you.
• Many persons can learn on one iPad. Each person has a picture, and the app keeps the lessons of each person. There are no accounts.
• At this time, Learn is only in English. The other screens are in 9 languages.

OTHER SIZES
Cubeulator also solves 2×2, 4×4 and 5×5 cubes. You can scan them, enter the colours, or paste a scramble from a timer or a puzzle website.

DEVICES AND DISPLAY
• For iPhone and iPad.
• 9 languages: English, Deutsch, Français, Español, Japanese, Simplified Chinese, Hebrew, Arabic and Yiddish. At this time, the lessons of Learn are only in English.
• Light and dark themes, and 3 styles for the 3D cube.
• The colours also have marks. You can identify them without colour vision.
• The app obeys the Reduce Motion setting of your device.

PRIVACY
• The app reads the camera picture on your device. It does not save the picture or send it.
• There are no accounts, no ads and no analytics. The app does not monitor you.
• The app is free and open source. The licence notices are in the app. The source code is at github.com/iainchesworthlabs/cubeulator.

Cubeulator has no relation to the owners of cube trade marks. These owners did not give approval for the app.
```

The promotional text, the description, the release notes and the review notes are in Simplified Technical English,
by the rules in [Writing the site pages](site-style.md). The subtitle is the app's own tagline and stays as it is.

**The words are checked against the dictionary of ASD-STE100, issue 9 (2025-01-15).** The dictionary is ASD's copyright and is not in the repository. Words such as "scan", "solve", "scramble" and "sticker" are not in it as approved words. They stay as technical nouns and technical verbs of this subject. When you change this text, check the new words against the dictionary.

Before pasting, check three things against the build that is being submitted: the Reduce Motion line (the app follows
the device's request "where Qt can read it"), and the languages line (8 of the 9 are machine-assisted translations), and the lines about Learn: Learn is in English only (its strings have no translation yet; `python tools/i18n/strings_to_ts.py --status` shows the count), and the line about read aloud is true only where the device has a system voice.
The description does not claim VoiceOver support: the app's accessibility is checked by automated tests and has not
been tried with VoiceOver (see [Accessibility](accessibility.md)). Add the claim only after trying it on a phone.

### What's New (1.0.0)

```text
This is the first release on the App Store.

• The app has a new icon.
• Learn is new. You learn to solve the 3×3 cube and the 2×2 cube, one short lesson at a time.
• You can use the full app with a keyboard and a screen reader.
• The app obeys the Reduce Motion setting of your device.
• All the words on the scan and solve screens are in your language.
• When you let the app use the camera, it goes directly to the scan.
```

### Review notes (App Review Information)

```text
Cubeulator has no account and no sign-in. Thus there is no demo account.

The scan screen uses the camera to read the colours of a 3x3 puzzle cube. The solve screen uses the camera to see your turns. The app examines each picture in memory. It does not save the pictures or send them. The app does not use the internet, and it sends no data to us.

If you do not have a cube, you can see the solve screen as follows:
1. On the start screen, tap “Different size of cube”.
2. Tap 3x3.
3. Type a scramble, for example: R U R' U' F2 D
4. Tap “Solve it”.
The solve screen then shows the 3D cube and the moves.

Learn is a mode with lessons for the solution. To see it, tap “Learn to solve it” on the start screen. No account is necessary. In a lesson, tap “It is done” to continue without the camera.

The source code is public, with the GPL licence: https://github.com/iainchesworthlabs/cubeulator
To see the licence and the third-party notices in the app, tap Settings, About, Licences.

DEVELOPER TOOL AND LOCAL NETWORK
The app includes Tracy, an open-source profiler for developers. It measures the speed of the app. It is off by default. When it is off, the app opens no network port and sends no data.

To see it:
1. On the start screen, tap Settings, then About Cubeulator.
2. Tap the version number 5 times. The app then shows a Developer row.
3. Tap Developer. Then turn on “Profile with Tracy”.

The screen then shows an address on the local network. The Tracy program on a computer on the same network can connect to that address. The app sends it times, the names of tasks and data about the device. It does not send pictures. Only this tool uses the local network, and iOS asks for access when you turn it on. This access is not necessary to use the app. After you turn the switch off, the profiler stops when you close the app.
```

### App Privacy ("nutrition label")

Answer **Data Not Collected**. It matches [Privacy](privacy.md): the picture is processed on the device and not
kept, the history file and the settings stay on the device, and the app has no account, no analytics, no crash upload
and no tracking. `NSPrivacyTracking` is `false` in the privacy manifest to match.

The build contains the Tracy profiler ([Profiling](profiling.md#on-an-iphone-or-ipad)), which can send data off the
device, so the answer was checked against it. Apple's
[definition](https://developer.apple.com/app-store/app-privacy-details/) of *collect* is to send data off the device in
a way that lets the developer or a partner of the developer keep access to it. The profiler does not do that. It is off until a person
finds the Developer screen and turns it on, and it then answers a computer on that person's own network. Nothing goes
to us or to a partner. If the app ever sends a measurement to a server, this answer changes.

### Other questions App Store Connect asks

| Question | Answer |
| --- | --- |
| Encryption | The build says `ITSAppUsesNonExemptEncryption` is `false` (it uses none beyond the system's), so the question is not asked |
| Content rights | Yes, the app contains third-party content: the open-licensed fonts and icons listed in Licences. The owner has the necessary rights to it |
| Advertising identifier | No |
| Sign-in required | No |
| Government or health apps, news, kids category | No |
| Export compliance, US/France | None beyond the above |
| Availability | All countries and regions, mainland China included (the owner's choice, 2026-12-10). Release it manually after approval ("Manually release this version") so the day is chosen |
| China: ICP filing number | Leave the field blank (the owner's decision). Apple's own page for the account says whether it is needed for a free app |

## Screenshots

App Store Connect needs a set for the **6.3-inch iPhone display, 1206 × 2622 px**, and, since the app runs on the
iPad, one for the **13-inch iPad display, 2064 × 2752 px** (portrait, PNG or JPEG, no transparency, 1 to 10
images). A set for the 6.9-inch iPhone is optional.

| Set | Folder |
| --- | --- |
| iPhone 6.3-inch (required) | `docs/store/screenshots/iphone-6.3/` |
| iPhone 6.9-inch (optional) | `docs/store/screenshots/iphone-6.9/` |
| iPad 13-inch (required) | `docs/store/screenshots/ipad-13/` |

The shots and their captions are the table in [Identity](design/identity/README.md#store-screenshots)
(captions are `store.caption.*` in `docs/design/strings.json`). They come from the screenshot tour, with a drawn cube
as the camera picture: **no camera frame of a real room or a person is ever used.** There are **seven** shots, numbered 1 to 4 and 6 to 8. The caption "Colours that you can identify" (number 5) is about the marks on the cube colours in the dark theme, and the
tour's dark picture does not show them, so it is left out until the tour does. Shots 7 and 8 are Learn's path and one lesson, with the captions "Learn to solve the cube" and "Short lessons with pictures" (`store.caption.7` and `store.caption.8`). The solved picture (shot 6 in the file
name) carries the caption "Solved", the same word as its own heading. The camera picture in shots 2 and 3 is the
tour's drawn stand-in room, a grey wall with coloured rectangles. Regenerate them with
`tools/store/make_screenshots.py` (the script's own header says how). Look at every picture before uploading: the
tour is checked for being written and not blank, not for being right. One thing to look at on 2026-12-16: in shot 8 the caption under the second drawing is cut off by the buttons, as the lesson is scrolled. The first shot (the start screen) was retaken after the pull request that shows the cube from above had merged, so it shows the top of the cube.

**The order to upload them in** is 1, 7, 8, 2, 3, 4, 6: the start screen, the two shots of Learn, then the scan, the solve and the finish. The first three are the ones that show in a search.

## Header and search images

Apple's *creative assets*, shown on iOS and iPadOS 27 and later. They are optional: without them the store shows
the screenshots.

| Where in App Store Connect | File | Size |
| --- | --- | --- |
| Product page header | `docs/store/creative/product-page-header.png` | 3840 × 1646 |
| Search results | `docs/store/creative/search-results.png` | 3840 × 2560 |

Neither has any words in it, so one of each serves every language. `tools/store/make_creative_assets.py` draws
them and keeps what matters inside Apple's safe area. Look at them in App Store Connect's preview before
submitting. The sizes and rules are Apple's
[creative assets specifications](https://developer.apple.com/help/app-store-connect/reference/app-information/creative-assets-specifications/),
read on 2026-12-10.

## Steps for the account holder

1. **Merge the work for 1.0.0** into `develop`, then cut the release the usual way ([Cutting a release](releasing.md)).
   A real release uploads the iPhone build to TestFlight with the next build number.
2. **Install that build from TestFlight and use it on a phone and on an iPad**: scan a real cube, follow a solve,
   turn the device, open Settings, About, Licences, and check the camera permission text. Apple reviews the iPad
   too. The camera and the 3D cube have had little
   use on a phone so far ([the iPhone build](guide/iphone.md)).
3. **Look at the email from Apple** about the upload. A line naming `ITMS-91053` (missing API declaration) means
   a category is missing from `packaging/ios/PrivacyInfo.xcprivacy`: add it with the reason Apple names, run the
   release again.
4. **App Store Connect**, the app's page, **iOS App**, version 1.0.0: paste the text above, add both sets of screenshots
   and the header and search images, the support, marketing and privacy URLs, set the price to Free, answer the age rating and *App Privacy*, and
   pick the TestFlight build.
5. **Add the review notes** (above) and choose **Manually release this version**.
6. **Submit for Review.** Apple's first answer usually comes within a day or two. If it is a rejection, the
   message names the guideline; the likeliest are 5.1.1 (the camera text and the privacy policy page, which
   exist) and 2.1 (the reviewer could not get past the camera: the review notes give the typed-scramble route).
7. **After approval**, press **Release This Version**, then change the places that say "TestFlight" and "not in the
   App Store": [The iPhone build](guide/iphone.md), `docs/features.md`, `docs/press.md`, the README and
   `docs/whats-new.md`, and add the App Store link. A release is not complete until the site stops saying it is on
   TestFlight only.
8. **Keep the build current.** A TestFlight build lasts 90 days but an App Store build does not expire. The
   provisioning profile lasts a year and the distribution certificate has its own expiry
   ([when the signing runs out](ios-signing.md#when-the-signing-runs-out)).

## What Apple can still say no to

- **Trade marks.** The listing keeps "Rubik's" out; the app's own text should be checked for it too.
  `docs/design/identity/README.md` already says the name and the icon should be looked at before a store release;
  that has not been done by anyone but the maintainer.
- **A statement that is not true on the phone.** Every claim in the description is one the guide makes; the ones
  to check on the device are in the note under the description.
- **The first launch with no camera permission.** The app shows *Camera access is off* and offers Settings; a
  reviewer who taps *Don't Allow* can still reach the typed route through *Different size of cube*.
