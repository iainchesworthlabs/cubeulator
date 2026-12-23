# In your browser

Cubeulator runs in a web browser as WebAssembly. The Windows, macOS and Linux apps are also available. It is the same
app, with the same solver, the same camera reader and the same screens. The source is the same.

[Open Cubeulator](../../app/){ .md-button .md-button--primary target=_blank rel=noopener }

It opens in a new tab, because the app uses the full window. On a phone, it uses the full screen.

If you have no camera, [open a scrambled cube](../../app/?demo=7){ target=_blank rel=noopener }. It shows the solve
screen with a solution. Each number after `demo=` gives a different scramble. `&size=5` makes the cube a
5x5. The size can be 2 to 9.

The other pages of the [user guide](index.md) are about the screens and how to use them. This page is about how to use
the app in a browser.

## Necessary items { #what-you-need }

- A new version of Chrome, Edge, Firefox or Safari. WebAssembly
  threads, WebAssembly SIMD and WebGL 2 are necessary. Safari has all 3 from version 16.4.
- A camera, if you want to scan a cube. Use the rear camera of a phone, or the
  webcam of a laptop.
- An https page. The camera is available only to `https://` pages and to
  `localhost`. This site uses `https://`.
- Service workers. The browser must let the site use them. Some browsers turn
  them off in private windows. If the page cannot start, it shows a message. See
  [below](#how-it-works-in-short) for the function of the service worker.

On the first visit, the browser downloads the app. Then the page reloads one
time. The subsequent visits start from the cache of the browser.

## Privacy

The page is a set of files. The app has no server. The data that the app sees
stays on your device. The page reads the camera frames and solves the cube in
your browser.

The browser shows a question about camera access when the app first opens the
camera. The browser also shows an indicator when the camera is on. You can remove
the permission at all times in the site settings in the address bar. The browser
keeps the settings of the app only in its local storage for this site.

## Differences from the desktop apps

| | Desktop apps | In the browser |
|---|---|---|
| **Camera permission** | The system shows a question when the app first opens a camera | The browser shows the same question. It hides the names of the cameras until you give access to one. Before that, the list shows *Back camera* and *Front camera*. After that, the app reads the list again and shows the names. On a phone, the scan opens the back camera. The **Change camera** button on the scan screen changes to the front camera, and back again |
| **Exposure and white balance** | On Windows, locked for a scan if the camera lets the app do this | Locked for a scan if the browser and the camera let the app do this. Chrome and Edge lock them if the camera has a manual exposure or white balance. Then they make sure that the camera did this. Firefox and Safari do not give these controls to a page. The driver of the camera can also prevent it. If they are not locked, the automatic controls of the camera operate. If the light changes, the colours can then change between sides. Thus, scan in stable light. The [diagnostics](https://github.com/iainchesworthlabs/cubeulator/blob/develop/docs/diagnostics.md) record shows the controls that the camera gave |
| **Settings** | The settings stay when you close the app | The browser keeps the settings in its local storage for this site. They stay after a reload. If you remove the data of the site, you remove the settings |
| **Text** | The fonts of the system | A browser has no system fonts. Thus, the app includes Japanese and Simplified Chinese typefaces. These are Noto Sans JP and SC. Each typeface has only the characters of the translation and the language names. The sizes are approximately 350 and 270 kilobytes. The app draws all other text with the typeface that comes with Qt. This includes the special German, French and Spanish letters |
| **Speed** | Full speed | The solver and the reader run as WebAssembly. The results are the same. The app is a small quantity slower |

## How the browser version operates { #how-it-works-in-short }

The build for the browser uses [Emscripten](https://emscripten.org/) and Qt for WebAssembly. The app draws with
WebGL. The camera is the `getUserMedia()` function of the browser.

The threads are Web Workers with shared memory. Browsers let a page use shared memory only if the server sends the page
with 2 headers. These headers isolate the page from other sites.

Some web servers cannot send the headers. Thus, the app includes a small service worker. The service worker adds the headers to
the files of the app and reloads the page one time. It operates only in the `/app/` folder. It does not change other parts
of this site.

The reader of the scan runs on the primary thread of the page. A slow frame is a frame that the page does not draw. The
[developer notes](https://github.com/iainchesworthlabs/cubeulator/blob/develop/docs/web.md) tell you how to make and
measure the build.

## How to host the app { #hosting-it-yourself }

Each release includes the same site as the file `Cubeulator-<version>-web.zip`. The file has only the files of the site,
the licence, the third-party notices and a `HOSTING.txt` file. `HOSTING.txt` gives the instructions for a host. Unzip the
file and put it on a web server that uses https:

```sh
unzip Cubeulator-<version>-web.zip
python3 -m http.server 8000 --directory Cubeulator-<version>-web
# then open http://localhost:8000/
```

The same workflow makes the zip from the same commit as the installers. The `SHA512SUMS` of the release, the GPG
signatures and the provenance attestation include the zip. See [Verify a download](verify.md). This site has the same
files, and thus the 2 copies are the same.
