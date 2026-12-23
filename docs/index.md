---
template: marketing.html
title: Cubeulator
title_tag: "Cubeulator: a Rubik's Cube solver that uses a camera"
description: "Show each side of a scrambled Rubik's Cube to the camera. Cubeulator reads the cube, solves it and shows the turns on a 3D cube. You can also learn to solve the cube without the app. The camera picture stays on your device."
---
<section class="icl-hero icl-hero--app"><div class="icl-wrap"><div class="icl-hero__grid">
<div>
<img class="icl-hero__icon" src="assets/img/icon.svg" width="80" height="80" alt="The Cubeulator icon: an ink drawing of a cube on light paper. Its top layer is red and is in the middle of a turn. The two sides are blue and green.">
<h1>Cubeulator</h1>
<p class="icl-lead">Show each side of a scrambled Rubik's Cube to your camera. Cubeulator reads the full cube and finds a solution. It shows you the turns, one at a time, on a 3D cube. You can also learn to solve the cube without the app.</p>
<div class="icl-actions" id="get">
<a class="icl-button" href="#download">Get Cubeulator</a>
<a class="icl-button icl-button--ghost" href="app/">Try it in your browser</a>
</div>
<ul class="cu-platforms" aria-label="Systems for Cubeulator">
<li><strong>Windows, macOS and Linux</strong><span>Download from GitHub</span></li>
<li><strong>In a browser</strong><span>No installation</span></li>
<li><strong>iPhone and iPad</strong><span>TestFlight, for invited testers only</span></li>
</ul>
<p class="icl-hero__meta">No account &middot; No uploads &middot; No internet necessary on a computer &middot; 9 languages</p>
</div>
<div class="cu-shots">
<figure class="cu-window"><picture><source srcset="guide/img/solve-middle-wide-dark.webp" media="(prefers-color-scheme: dark)"><img src="guide/img/solve-middle-wide-light.webp" width="900" height="640" alt="The solve screen on a computer. A 3D cube moves the layer to turn. The screen shows the line Hold yellow on top, green at the front. The five stages of the Beginner method are on the right, with a Next turn button."></picture></figure>
<figure class="icl-device"><img src="guide/img/solve-middle-narrow-light.webp" width="390" height="844" alt="The same screen in the phone layout. The 3D cube is at the top. Below it are the method buttons, the stage in progress, and the Previous and Next turn buttons."></figure>
</div>
</div></div></section>

<section class="icl-section" id="how"><div class="icl-wrap">
<h2>Scan, solve, turn</h2>
<ol class="cu-steps">
<li><h3>Scan</h3><p>Show each side of the cube to the camera, in all sequences and directions. The app identifies each side by the colour of its centre, which does not move. The scan is complete when the 6 sides make only one correct cube.</p></li>
<li><h3>Solve</h3><p>Select a method. <em>Beginner</em> solves the cube one layer after the other, in approximately 100 turns. <em>Intermediate</em> uses the method of fast solvers, in approximately 50 turns. <em>Advanced</em> uses the smallest number of turns, approximately 20.</p></li>
<li><h3>Turn</h3><p>The 3D cube moves the layer to turn in the correct direction. The screen also gives the turn in words. Turn your cube. Then press Next turn, or let the camera see your turn. When the camera sees your turn, the solution goes to the next turn automatically.</p></li>
</ol>
<p>Read the <a href="guide/">user guide</a>, or see <a href="guide/how-it-works/">how the app operates</a>.</p>
</div></section>

<section class="icl-section icl-section--tint" id="features"><div class="icl-wrap">
<h2>Functions</h2>
<ul class="icl-points">
<li><h3>Reads your cube</h3><p>The app finds the 9 stickers of each side and names their colours. If it reads a sticker incorrectly, you can correct it by hand on the colours screen. It is not necessary to scan again.</p></li>
<li><h3>Shows you how to solve it</h3><p>Learn has short lessons with pictures for the 3&times;3 and the 2&times;2. Try each step on your cube. Then the camera examines your cube. Learn is only in English. <a href="guide/learn/">Learn to solve it</a></p></li>
<li><h3>Three methods</h3><p>You can change the method at all times, also in the middle of a solution. The solution then starts from the position of the cube at that time.</p></li>
<li><h3>2&times;2 to 5&times;5</h3><p>You can scan the cube, or type the scramble or the colours. The 3D cube has the same number of layers as your cube.</p></li>
<li><h3>Sees your turns</h3><p>Make the turn in view of the camera. The solution then goes to the next turn. It does not go to the next turn while the cube and the solution do not agree.</p></li>
<li><h3>Private</h3><p>Your device reads the camera picture and does not keep it. There is no account, no telemetry and no update check. The code that this project wrote for the app does not use the network.</p></li>
<li><h3>Free software</h3><p>The source is on GitHub with the GNU General Public License. Each release has signatures, build attestations and bills of materials.</p></li>
</ul>
<p><a href="features/">All the features</a></p>
</div></section>

<section class="icl-section" id="screens"><div class="icl-wrap">
<h2>Pictures of the app</h2>
<p class="cu-note">These are screenshots of the app. A drawing replaces the camera picture. Thus, there are no persons in the pictures.</p>
<div class="cu-gallery cu-gallery--wide">
<figure><div class="cu-window"><img src="guide/img/scan-reading-wide-light.webp" width="900" height="640" loading="lazy" alt="The scan screen with one side in view. A dot is on each of the nine stickers. The first of the six chips along the bottom starts to fill."></div><figcaption>The scan screen. A dot shows on each sticker that the app found. A chip fills when the camera reads a side.</figcaption></figure>
<figure><div class="cu-window"><picture><source srcset="guide/img/solution-middle-wide-dark.webp" media="(prefers-color-scheme: dark)"><img src="guide/img/solution-middle-wide-light.webp" width="900" height="640" loading="lazy" alt="The solution screen. A list shows the stages and all the turns, with one group for each stage. A 3D cube is adjacent to the list, with Previous, Play and Next buttons."></picture></div><figcaption>The full solution, with one group of turns for each stage. You can look at it again.</figcaption></figure>
<figure><div class="cu-window"><picture><source srcset="guide/img/solve-big-middle-wide-dark.webp" media="(prefers-color-scheme: dark)"><img src="guide/img/solve-big-middle-wide-light.webp" width="900" height="640" loading="lazy" alt="The solve screen for a 5x5 cube. A layer in the middle of the cube moves. The move line names it as layer 2, quarter turn."></picture></div><figcaption>A 5&times;5. The screen names a layer in the middle of the cube. It counts the layer from a side.</figcaption></figure>
<figure><div class="cu-window"><img src="guide/img/colours-wide-light.webp" width="900" height="640" loading="lazy" alt="The colours screen. The top and front sides of a 4x4 have their colours. The cube is adjacent to them, with the number of stickers that have no colour."></div><figcaption>Use this screen to correct a sticker that the camera read incorrectly, or to enter a cube by hand.</figcaption></figure>
</div>
<p>The <a href="guide/">user guide</a> shows the start screen, <a href="guide/scan/">the scan</a> and <a href="guide/settings/">settings</a>, with a light and a dark appearance.</p>
</div></section>

<section class="icl-section icl-section--tint" id="download"><div class="icl-wrap">
<h2>Get Cubeulator</h2>
<ul class="cu-platform-cards">
<li>
<p class="cu-state">Free download</p>
<h3>Windows, macOS and Linux</h3>
<p>An installer for each system is on GitHub. Use Windows 10 or newer (64-bit), macOS 14.4 or newer on Apple silicon, or Debian, Ubuntu or Fedora. The installers do not have a Microsoft or Apple certificate. Thus, Windows and macOS show a warning when you first open the app. The <a href="guide/install/">install guide</a> shows where to click. You can also <a href="guide/verify/">verify</a> each file.</p>
<a class="icl-button" href="https://github.com/iainchesworthlabs/cubeulator/releases">Packages on GitHub</a>
</li>
<li>
<p class="cu-state">No installation</p>
<h3>In a browser</h3>
<p>The same app runs as WebAssembly in a new version of Chrome, Edge, Firefox or Safari. A camera is necessary. The app runs on your device and does not send data.</p>
<a class="icl-button" href="app/">Open Cubeulator</a>
</li>
<li>
<p class="cu-state">Invited testers</p>
<h3>iPhone and iPad</h3>
<p>The app is on TestFlight for invited testers. There is no public link. Version 1.0 will be a free app in the App Store. Use iOS 18 or newer, or iPadOS 18 or newer. Before version 1.0, you can use the browser version on a phone or a tablet.</p>
<a class="icl-button icl-button--ghost" href="guide/iphone/">About the iPhone and iPad build</a>
</li>
</ul>
<p>There is no Android app. On an Android phone, use the browser version.</p>
<p>The newest version is 1.0.0-rc.3, of 17 December 2026. It is a release candidate for 1.0. <a href="whats-new/">What's new</a> &middot; <a href="features/#good-to-know">Read this before you start</a></p>
</div></section>
