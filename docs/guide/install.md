# Install the app

Cubeulator has an installer for each desktop system. An account is not
necessary, and you do not register.

Download the installer for your system from the
[Releases page](https://github.com/iainchesworthlabs/cubeulator/releases/latest).
The page shows the newest version that is not a beta. In the names below,
`<version>` is the number of the release, for example `1.1.0`.

| System | File | Necessary system |
| --- | --- | --- |
| Windows | `Cubeulator-<version>-windows-x64.exe` | Windows 10 or newer, 64-bit |
| macOS | `Cubeulator-<version>-macos-arm64.dmg` | macOS 14.4 or newer, on a Mac with Apple silicon (M1 or newer) |
| Debian, Ubuntu | `Cubeulator-<version>-linux-x64.deb` | Debian 13 or newer, or Ubuntu 24.04 or newer. 64-bit x86, X11 or XWayland |
| Fedora | `Cubeulator-<version>-linux-x64.rpm` | 64-bit x86, X11 or XWayland |

The app for iPhone and iPad is free in the [App Store](https://apps.apple.com/app/id6828325172).
See [the iPhone and iPad app](iphone.md).

Each release also has a `SHA512SUMS` file and GPG signatures. They are not
necessary to use the app. [Verify a download](verify.md) shows how to make sure
that a download is the file that this project made.

## When you first start the app { #first-run }

The installers do not have a certificate from Microsoft or Apple. Thus, each
system shows a warning before it starts the app for the first time. This is
usual.

=== "Windows"

    1. Start the installer. Windows tells you that administrator permission is
       necessary, because the app is for all users. The installer puts the app in
       `C:\Program Files\Cubeulator` and adds one item to the Start menu.
    2. If Windows shows **Windows protected your PC**, select *More info*. Then
       select *Run anyway*.
    3. Start **Cubeulator** from the Start menu.

    When the app first opens the camera, Windows can show a question about camera
    access. If the scan screen shows *Camera not available*, look at *Settings >
    Privacy & security > Camera*. **Camera access** and **Let desktop apps access
    your camera** must be on.

    To remove the app, use *Settings > Apps > Installed apps*.

=== "macOS"

    1. Open the disk image. Drag **Cubeulator** onto **Applications**.
    2. The app does not have notarisation from Apple. For the first start, right-click
       the app in Applications and select *Open*. Then select *Open* again. As an
       alternative, try to open the app. Then select *Open Anyway* in *System
       Settings > Privacy & Security*.
    3. When the app first opens the camera, macOS shows a question. Select *OK*. If
       you selected *Don't Allow*, turn Cubeulator on in *System Settings > Privacy
       & Security > Camera*. Then start the app again.

    To remove the app, drag it from Applications to the Bin.

=== "Debian, Ubuntu"

    ```sh
    sudo apt install ./Cubeulator-<version>-linux-x64.deb
    ```

    Start **Cubeulator** from the application menu, or run `cubeulator`.
    Cubeulator reads the camera through Video4Linux. You can use a webcam that shows
    as `/dev/video0`. Your user must have permission to open the webcam. On most
    desktops this is automatic.

    To remove the app, run `sudo apt remove cubeulator`.

=== "Fedora"

    ```sh
    sudo dnf install ./Cubeulator-<version>-linux-x64.rpm
    ```

    Start **Cubeulator** from the application menu, or run `cubeulator`.
    Cubeulator reads the camera through Video4Linux. You can use a webcam that shows
    as `/dev/video0`.

    To remove the app, run `sudo dnf remove $(rpm -qa | grep -i '^cubeulator')`.

The Linux packages draw with X11. On a Wayland desktop, this is XWayland.
For Japanese and Chinese, a CJK font on the system is necessary. The packages
recommend Noto Sans CJK: `fonts-noto-cjk` on Debian and Ubuntu, and
`google-noto-sans-cjk-fonts` on Fedora.

## In a browser

No installation is necessary. [Open Cubeulator in your browser](web.md). It is the
same app, and it runs on your device. To use the camera, you must have a new
version of the browser and an https page.

Each release also has the same site as `Cubeulator-<version>-web.zip`. Use this
file to host the site on your server. See
[How to host the app](web.md#hosting-it-yourself).

## Updates { #updating }

Cubeulator does not look for updates and does not use the internet. To update,
download the newer package. Then install it. It replaces the previous version.
Cubeulator keeps your settings.

## Next

[Scan a cube](scan.md).
