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
| Listing text | Below |
| Screenshots | Five for the iPhone and five for the iPad, in `docs/store/screenshots/` (see [Screenshots](#screenshots)) |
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
| **Promotional text** (147) | Hold your cube up to the camera and follow one turn at a time, in plain words, until it is solved. Free, with no account and nothing sent anywhere. |
| **Keywords** (92) | cube,puzzle,solver,solve,3x3,2x2,4x4,5x5,scan,camera,speedcube,algorithm,beginner,CFOP,learn |
| **Primary category** | Utilities (the build's `LSApplicationCategoryType` is already `public.app-category.utilities`) |
| **Secondary category** | Education |
| **Price** | Free, no in-app purchases |
| **Copyright** | 2026 Iain Chesworth Labs |
| **Support URL** | `https://iainchesworthlabs.com/cubeulator/support/` |
| **Marketing URL** | `https://iainchesworthlabs.com/cubeulator/` |
| **Privacy policy URL** | `https://iainchesworthlabs.com/cubeulator/privacy/` |
| **Version** | 1.0.0 |
| **Age rating** | 4+: answer *None* to every question (no violence, no mature content, no web access, no user-generated content, no gambling, no purchases) |

### Description

```text
Cubeulator solves your 3×3 cube puzzle and shows you how, one turn at a time.

Hold each side of your scrambled cube up to the camera. Cubeulator reads the colours, checks that the six sides can really be a cube, and works out the solution. Then it walks you through it: a 3D cube on the screen shows the layer to turn, a short instruction says which way, and the app moves on when it sees you make the turn.

SCAN
• Show the six sides in any order and either way up.
• Hold the cube on a corner and it uses two or three sides at once.
• If it misread a colour, check the colours side by side and paint over any sticker.

SOLVE YOUR WAY
• Beginner: layer by layer, in stages you can learn, about 100 turns.
• Intermediate: the way fast solvers do it, about 50 turns.
• Advanced: the fewest turns, about 20.
• Change your mind half-way: the cube is solved again from where it stands now.

FOLLOW IT
• Every stage says what it is for, in plain words.
• The camera follows how you hold the cube, and the solution steps on when you make the turn.
• Turn the wrong side and it tells you which.
• Review the whole solution afterwards, step by step.

OTHER SIZES
• 2×2, 4×4 and 5×5 too: scan them, paste a scramble from a timer or puzzle site, or paint the colours in.

MADE FOR EVERYONE
• For iPhone and iPad.
• Nine languages: English, Deutsch, Français, Español, Japanese, Simplified Chinese, Hebrew, Arabic and Yiddish.
• Light and dark appearance, three looks for the 3D cube, and colours that carry a mark as well, so they can be told apart without colour.
• Works with VoiceOver and respects the device's Reduce Motion setting.

PRIVATE
• The camera picture is read on your device and is never saved or sent anywhere.
• No account, no ads, no tracking, no analytics.
• Free, and open source: the code and the licence notices are in the app and at github.com/iainchesworthlabs/cubeulator.

Cubeulator is an independent project. It is not affiliated with or endorsed by the owner of any cube trade mark.
```

Before pasting, check three things in the text against the build that is being submitted: the VoiceOver line
(the app's accessibility is checked by automated tests and has not been tried with VoiceOver; see
[Accessibility](accessibility.md)) and the Reduce Motion line (the app follows the device's request "where Qt can
read it"), and the nine-languages line (eight of the nine are machine-assisted translations). If the owner has
not tried VoiceOver on the phone, take that bullet out rather than promise it.

### What's New (1.0.0)

```text
The first release on the App Store.

• A new icon.
• The whole app works with a keyboard and a screen reader, and follows your device's Reduce Motion setting.
• Every word of the scan and solve screens is in the language you chose.
• Allowing the camera takes you straight on to the scan.
```

### Review notes (App Review Information)

```text
Cubeulator needs no account and has no sign-in, so there is no demo account.

The camera is used on the scan screen to read the colours of a 3x3 puzzle cube, and on the solve screen to follow the turns. The picture is analysed in memory and never stored or sent anywhere; the app's own code makes no network connections.

If you have no cube to hand, you can still see everything after the scan: on the start screen choose "Another size of cube", pick 3x3, type a scramble such as  R U R' U' F2 D  and press "Solve it". The solve screen then shows the 3D cube and the moves.

The source code is public under the GPL: https://github.com/iainchesworthlabs/cubeulator. The licence, the third-party notices and the source address are in the app under Settings, About, Licences.
```

### App Privacy ("nutrition label")

Answer **Data Not Collected**. It matches [Privacy](privacy.md): the picture is processed on the device and not
kept, the history file and the settings stay on the device, and the app has no network calls, no account, no
analytics, no crash upload and no tracking. `NSPrivacyTracking` is `false` in the privacy manifest to match.

### Other questions App Store Connect asks

| Question | Answer |
| --- | --- |
| Encryption | The build says `ITSAppUsesNonExemptEncryption` is `false` (it uses none beyond the system's), so the question is not asked |
| Content rights | The app contains no third-party content. The fonts and icons are open-licensed and listed in Licences |
| Advertising identifier | No |
| Sign-in required | No |
| Government or health apps, news, kids category | No |
| Export compliance, US/France | None beyond the above |
| Availability | All countries and regions, the owner's choice. Release it manually after approval ("Manually release this version") so the day is chosen |

## Screenshots

Apple needs a set for the **6.9-inch iPhone display, 1320 × 2868 px**, and, since the app runs on the iPad, one
for the **13-inch iPad display, 2064 × 2752 px** (portrait, PNG or JPEG, no transparency, 1 to 10 images). It
scales each set for the smaller devices.

| Set | Folder |
| --- | --- |
| iPhone 6.9-inch | `docs/store/screenshots/iphone-6.9/` |
| iPad 13-inch | `docs/store/screenshots/ipad-13/` |

The six shots and their captions are the table in [Identity](design/identity/README.md#store-screenshots)
(captions are `store.caption.*` in `docs/design/strings.json`). They come from the screenshot tour, with a drawn cube
as the camera picture: **no camera frame of a real room or a person is ever used.** There are **five** shots, not six:
the sixth caption, "Colours you can tell apart", is about the marks on the cube colours in the dark theme, and the
tour's dark picture does not show them, so it is left out until the tour does. The solved picture (shot 6 in the file
name) carries the caption "Solved", the same word as its own heading. The camera picture in shots 2 and 3 is the
tour's drawn stand-in room, a grey wall with coloured rectangles. Regenerate them with
`tools/store/make_screenshots.py` (the script's own header says how). Look at every picture before uploading: the
tour is checked for being written and not blank, not for being right.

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
- **A statement that is not true on the phone.** Every claim in the description is one the guide makes; the three
  to check on the device are in the note under the description.
- **The first launch with no camera permission.** The app shows *Camera access is off* and offers Settings; a
  reviewer who taps *Don't Allow* can still reach the typed route through *Another size of cube*.
