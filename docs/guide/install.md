# Installing

Cubeulator has an installer for each desktop system. You do not need to
register and you do not need an account.

Download the installer for your system from the
[Releases page](https://github.com/iainchesworthlabs/cubeulator/releases). The
newest version is the first on the list. In the names below, `<version>` is the
number of the release, for example `1.0.0-rc.1`.

| System | File | Needs |
| --- | --- | --- |
| Windows | `Cubeulator-<version>-windows-x64.exe` | Windows 10 or later, 64-bit |
| macOS | `Cubeulator-<version>-macos-arm64.dmg` | macOS 14.4 or later, on a Mac with Apple silicon (M1 or later) |
| Debian, Ubuntu | `Cubeulator-<version>-linux-x64.deb` | Debian 13 or later, or Ubuntu 24.04 or later. 64-bit x86, X11 or XWayland |
| Fedora | `Cubeulator-<version>-linux-x64.rpm` | 64-bit x86, X11 or XWayland |

The app for iPhone and iPad goes to TestFlight for testers that the author
invited. See [the iPhone and iPad build](iphone.md).

Every release also has a `SHA512SUMS` file and GPG signatures. You do not need
them to use the app. [Verifying a download](verify.md) shows how to check that a
download is the file that this project built.

## First run

Cubeulator does not sign the installers with a certificate from Microsoft or
Apple yet. So each system asks you before it runs the app for the first time.
This is normal.

=== "Windows"

    1. Run the installer. It asks for administrator permission, because it
       installs the app for every user. It puts the app in
       `C:\Program Files\Cubeulator` and adds one entry to the Start menu.
    2. If Windows says **Windows protected your PC**, choose *More info*. Then
       choose *Run anyway*.
    3. Start **Cubeulator** from the Start menu.

    The first time the app opens the camera, Windows can ask if the app can use
    the camera. If the scan screen says *Camera unavailable*, check *Settings >
    Privacy & security > Camera*. **Camera access** and **Let desktop apps access
    your camera** must both be on.

    To remove the app, use *Settings > Apps > Installed apps*.

=== "macOS"

    1. Open the disk image. Drag **Cubeulator** onto **Applications**.
    2. The app does not have notarisation from Apple. The first time, right-click
       the app in Applications and choose *Open*. Then choose *Open* again. You
       can also try to open the app. Then choose *Open Anyway* in *System
       Settings > Privacy & Security*.
    3. The first time the app opens the camera, macOS asks you. Choose *OK*. If
       you chose *Don't Allow*, turn Cubeulator on in *System Settings > Privacy
       & Security > Camera*. Then start the app again.

    To remove the app, drag it from Applications to the Bin.

=== "Debian, Ubuntu"

    ```sh
    sudo apt install ./Cubeulator-<version>-linux-x64.deb
    ```

    Start **Cubeulator** from the application menu, or run `cubeulator`.
    Cubeulator reads the camera through Video4Linux. A webcam that appears as
    `/dev/video0` works. Your user must have permission to open the webcam. On
    most desktops this is automatic.

    To remove the app, run `sudo apt remove cubeulator`.

=== "Fedora"

    ```sh
    sudo dnf install ./Cubeulator-<version>-linux-x64.rpm
    ```

    Start **Cubeulator** from the application menu, or run `cubeulator`.
    Cubeulator reads the camera through Video4Linux. A webcam that appears as
    `/dev/video0` works.

    To remove the app, run `sudo dnf remove $(rpm -qa | grep -i '^cubeulator')`.

The Linux packages draw with X11. On a Wayland desktop, this means XWayland.
Japanese and Chinese need a CJK font on the system. The packages recommend
Noto Sans CJK: `fonts-noto-cjk` on Debian and Ubuntu, and
`google-noto-sans-cjk-fonts` on Fedora.

## In a browser

You do not need to install anything. [Open Cubeulator in your browser](web.md).
It is the same app, and it runs on your device. For the camera, it needs a
current browser and a secure page.

Each release also has the same site as `Cubeulator-<version>-web.zip`. Use this
file to host the site yourself. See
[Hosting it yourself](web.md#hosting-it-yourself).

## Updating

Cubeulator never checks for updates and never contacts a server. To update,
download the newer package. Install it over the old one. Cubeulator keeps your
settings.

## Next

[Scan a cube](scan.md).
