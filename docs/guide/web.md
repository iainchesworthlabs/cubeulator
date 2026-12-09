# In your browser

Cubeulator runs in a web browser as WebAssembly. The Windows, macOS and Linux apps are also available. It is the same
app, with the same solver, the same camera reader and the same screens. The source is the same.

[Open Cubeulator](../../app/){ .md-button .md-button--primary target=_blank rel=noopener }

It opens in its own tab, because it needs the whole window. On a phone, it needs the whole screen.

If you have no camera, [open a scrambled cube](../../app/?demo=7){ target=_blank rel=noopener }. It shows the solve
screen with a solution that is ready. Each number after `demo=` gives a different scramble. `&size=5` makes the cube a
5x5. The size can be 2 to 9.

The rest of the [user guide](index.md) describes the screens and how to use them. This page is about how to run the app
in a browser.

## What you need

- A current version of Chrome, Edge, Firefox or Safari. The page needs WebAssembly
  threads, WebAssembly SIMD and WebGL 2. Safari supports all 3 from version 16.4.
- A camera, if you want to scan a cube. Use the rear camera of a phone. The
  webcam of a laptop also works.
- A secure page. The camera is available only to `https://` pages and to
  `localhost`. This site uses `https://`.
- Service workers that the browser allows for the site. Some browsers turn them
  off in private windows. The page says so when it cannot start. See
  [below](#how-it-works-in-short) for the reason why the page needs a service
  worker.

On the first visit, the browser downloads the app. Then the page reloads one
time. Later visits start from the cache of the browser.

## Privacy

The page is static files. The app has no server to talk to. Nothing that the app
sees leaves your device. The page reads the camera frames and solves the cube in
your browser.

The browser asks for camera access the first time the app opens the camera. The
browser shows its own indicator when the camera is on. You can withdraw the
permission at any time in the site settings in the address bar. The browser keeps
the settings of the app in its local storage for this site, and nowhere else.

## Differences from the desktop apps

| | Desktop apps | In the browser |
|---|---|---|
| **Camera permission** | The system asks the first time that the app opens a camera | The browser asks in the same way. The browser hides the names of the cameras until you allow one. Until then, the list says *Back camera* and *Front camera*. After you allow one, the app reads the list again and shows the cameras by name. On a phone, the scan opens the back camera. The **Switch camera** button on the scan screen changes to the front camera, and back again |
| **Exposure and white balance** | On Windows, locked for a scan if the camera allows it | Locked for a scan if the browser and the camera both allow it. Otherwise they are not locked. Chrome and Edge ask the camera to hold the exposure and white balance if the camera lists a manual exposure or white balance. Then they check that the camera did this. Firefox and Safari do not give a page these controls. The driver of a webcam or phone camera decides if it gives them. If the exposure and white balance are not held, the automatic controls of the camera run. Colours can then change between sides if the light changes, so scan under steady, even light. The [diagnostics](https://github.com/iainchesworthlabs/cubeulator/blob/develop/docs/diagnostics.md) record shows what the camera allowed |
| **Settings** | The settings stay between launches | The browser keeps the settings in its local storage for this site. They stay after a reload. They are lost when you remove the data of the site |
| **Text** | The fonts of the system | A browser has no system fonts, so the app has its own Japanese and Simplified Chinese typefaces. These are Noto Sans JP and SC. Each typeface has only the characters of the translation and the language names. The sizes are about 350 and 270 kilobytes. The app draws all other text with the typeface that comes with Qt. This includes the accented German, French and Spanish letters |
| **Speed** | Native | The solver and the reader run as WebAssembly. The results are the same. The app is slightly slower |

## How it works, in short

The build for the browser uses [Emscripten](https://emscripten.org/) and Qt for WebAssembly. The app draws with
WebGL. The camera is the `getUserMedia()` function of the browser.

The threads are Web Workers on shared memory. Browsers allow shared memory only for a page that the server sends with 2
headers. These headers isolate the page from other sites.

A static host cannot always send the headers. For this reason,
the app includes a small service worker. The service worker adds the headers to the files of the app and reloads the
page one time. Its scope is the `/app/` folder, so it does not change anything else on this site.

The reader of the scan runs on the main thread of the page. A slow frame is a frame that the page does not draw. The
[developer notes](https://github.com/iainchesworthlabs/cubeulator/blob/develop/docs/web.md) describe how to make and
measure the build.

## Hosting it yourself

Each release includes the same site as the file `Cubeulator-<version>-web.zip`. The file has the files of the site and
nothing else. It also has the licence, the third-party notices and a `HOSTING.txt` file. `HOSTING.txt` says what a host
must do. Unzip the file and put it behind any static server, over https:

```sh
unzip Cubeulator-<version>-web.zip
python3 -m http.server 8000 --directory Cubeulator-<version>-web
# then open http://localhost:8000/
```

The same workflow builds the zip from the same commit as the installers. The `SHA512SUMS` of the release, the GPG
signatures and the provenance attestation cover the zip. See [Verifying a download](verify.md). The hosted copy serves
the same files, so the 2 copies behave in the same way.
