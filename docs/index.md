---
template: marketing.html
title: Cubeulator
title_tag: "Cubeulator: a Rubik's Cube solver that uses a camera"
description: "Show each side of a scrambled Rubik's Cube to the camera. Cubeulator reads the cube, solves it and shows the turns on a 3D cube. It also teaches you to solve the cube yourself. It uploads nothing."
---
<section class="icl-hero icl-hero--app"><div class="icl-wrap"><div class="icl-hero__grid">
<div>
<img class="icl-hero__icon" src="assets/img/icon.svg" width="80" height="80" alt="The Cubeulator icon: a cube drawn in ink on pale paper. Its top layer is red and turned part of the way round. The two sides are blue and green.">
<h1>Cubeulator</h1>
<p class="icl-lead">Show each side of a scrambled Rubik's Cube to your camera. Cubeulator reads the whole cube and finds a solution. It shows you the turns, one at a time, on a 3D cube. It can also teach you to solve the cube yourself.</p>
<div class="icl-actions" id="get">
<a class="icl-button" href="#download">Get Cubeulator</a>
<a class="icl-button icl-button--ghost" href="app/">Try it in your browser</a>
</div>
<ul class="cu-platforms" aria-label="Where Cubeulator runs">
<li><strong>Windows, macOS and Linux</strong><span>Download from GitHub</span></li>
<li><strong>In a browser</strong><span>Nothing to install</span></li>
<li><strong>iPhone and iPad</strong><span>TestFlight, for invited testers only</span></li>
</ul>
<p class="icl-hero__meta">No account &middot; Nothing uploaded &middot; Works offline on a computer &middot; 9 languages</p>
</div>
<div class="cu-shots">
<figure class="cu-window"><picture><source srcset="guide/img/solve-middle-wide-dark.webp" media="(prefers-color-scheme: dark)"><img src="guide/img/solve-middle-wide-light.webp" width="900" height="640" alt="The solve screen on a computer. A 3D cube moves the layer to turn. The screen shows the line Hold yellow on top, green facing you. The five stages of the Beginner method are on the right, with a Next turn button."></picture></figure>
<figure class="icl-device"><img src="guide/img/solve-middle-narrow-light.webp" width="390" height="844" alt="The same screen in the narrow layout of a phone. The 3D cube is at the top. Below it are the method buttons, the current stage, and the Previous and Next turn buttons."></figure>
</div>
</div></div></section>

<section class="icl-section" id="how"><div class="icl-wrap">
<h2>Scan, solve, follow</h2>
<ol class="cu-steps">
<li><h3>Scan</h3><p>Show each side of the cube to the camera, in any order and in any orientation. The camera knows each side by the colour of its centre, which never moves. A scan is 6 sides that make exactly one cube that can exist.</p></li>
<li><h3>Solve</h3><p>Choose a method. <em>Beginner</em> solves the cube layer by layer in about 100 turns. <em>Intermediate</em> uses the method that fast solvers use, in about 50 turns. <em>Advanced</em> uses the fewest turns, about 20.</p></li>
<li><h3>Follow</h3><p>The 3D cube moves the layer to turn in the correct direction. The screen also says the turn in words. Turn your cube. Then press Next, or let the camera see your turn. The camera stays on. When the camera sees your turn, the solution goes to the next turn without the button.</p></li>
</ol>
<p>Read the <a href="guide/">user guide</a>, or see <a href="guide/how-it-works/">how it works</a> in more detail.</p>
</div></section>

<section class="icl-section icl-section--tint" id="features"><div class="icl-wrap">
<h2>What it does</h2>
<ul class="icl-points">
<li><h3>Reads a real cube</h3><p>It finds the 9 stickers of each side and names the colour of each sticker from what the camera sees. If it reads a sticker wrong, you can correct it by hand on the colours screen. You do not scan again.</p></li>
<li><h3>Teaches you to solve it</h3><p>Learn has short lessons with pictures for the 3&times;3 and the 2&times;2. Try each step on your own cube. Then the camera checks your cube. Learn is in English for now. <a href="guide/learn/">Learn to solve it</a></p></li>
<li><h3>Three ways to solve it</h3><p>You can change the method at any time, even in the middle of a solution. The solution starts from the state that the cube has at that time.</p></li>
<li><h3>A 2&times;2 up to a 5&times;5</h3><p>You can scan the cube, or type in the scramble or the colours. The 3D cube has the same size as your cube.</p></li>
<li><h3>Follows your turns</h3><p>Make the turn that the screen asks for where the camera can see it. The solution then goes to the next turn. It never goes to the next turn while the cube and the solution disagree.</p></li>
<li><h3>Private by design</h3><p>Your device reads the camera picture and does not keep it. There is no account, no telemetry and no update check. The code that this project wrote for the app makes no network calls.</p></li>
<li><h3>Free software</h3><p>The source is on GitHub under the GNU General Public License. Each release has signatures, build attestations and bills of materials.</p></li>
</ul>
<p><a href="features/">All the features</a></p>
</div></section>

<section class="icl-section" id="screens"><div class="icl-wrap">
<h2>A look at it</h2>
<p class="cu-note">These are pictures of the app itself. Where a camera picture shows, it is a drawn stand-in, so nobody is in the pictures.</p>
<div class="cu-gallery cu-gallery--wide">
<figure><div class="cu-window"><img src="guide/img/scan-reading-wide-light.webp" width="900" height="640" loading="lazy" alt="The scan screen with one side in view. A dot is on each of the nine stickers. The first of the six chips along the bottom is partly full."></div><figcaption>The scan screen. A dot shows on each sticker that the app found. A chip fills when the camera reads a side.</figcaption></figure>
<figure><div class="cu-window"><picture><source srcset="guide/img/solution-middle-wide-dark.webp" media="(prefers-color-scheme: dark)"><img src="guide/img/solution-middle-wide-light.webp" width="900" height="640" loading="lazy" alt="The solution screen. A list shows the stages and every turn, in groups by stage. A 3D cube is beside the list, with Previous, Play and Next buttons."></picture></div><figcaption>The whole solution in groups by stage. You can look at it again.</figcaption></figure>
<figure><div class="cu-window"><picture><source srcset="guide/img/solve-big-middle-wide-dark.webp" media="(prefers-color-scheme: dark)"><img src="guide/img/solve-big-middle-wide-light.webp" width="900" height="640" loading="lazy" alt="The solve screen for a 5x5 cube. A layer inside the cube moves. The move line names it as layer 2, quarter turn."></picture></div><figcaption>A 5&times;5. The screen names a layer inside the cube. It counts the layer from a side.</figcaption></figure>
<figure><div class="cu-window"><img src="guide/img/colours-wide-light.webp" width="900" height="640" loading="lazy" alt="The colours screen. The top and front sides of a 4x4 have their colours. The cube is next to them, with a count of the stickers that you must still paint."></div><figcaption>Use this screen to correct a sticker that the camera misread, or to type in a cube.</figcaption></figure>
</div>
<p>The <a href="guide/">user guide</a> shows the start screen, <a href="guide/scan/">scanning</a> and <a href="guide/settings/">settings</a>, in light and dark.</p>
</div></section>

<section class="icl-section icl-section--tint" id="download"><div class="icl-wrap">
<h2>Get Cubeulator</h2>
<ul class="cu-platform-cards">
<li>
<p class="cu-state">Free download</p>
<h3>Windows, macOS and Linux</h3>
<p>An installer for each system is on GitHub. It needs Windows 10 or later (64-bit), macOS 14.4 or later on Apple silicon, or Debian, Ubuntu or Fedora. The installers do not have a Microsoft or Apple certificate yet. Because of this, Windows and macOS ask you to confirm the first time you open the app. The <a href="guide/install/">install guide</a> shows where to click. You can also <a href="guide/verify/">check</a> every file.</p>
<a class="icl-button" href="https://github.com/iainchesworthlabs/cubeulator/releases">Packages on GitHub</a>
</li>
<li>
<p class="cu-state">Nothing to install</p>
<h3>In a browser</h3>
<p>The same app runs as WebAssembly in a current Chrome, Edge, Firefox or Safari. It needs a camera and a secure page. This page is a secure page. The app runs on your device and sends nothing.</p>
<a class="icl-button" href="app/">Open Cubeulator</a>
</li>
<li>
<p class="cu-state">Invited testers</p>
<h3>iPhone and iPad</h3>
<p>The app is on TestFlight for invited testers. There is no public link. Version 1.0 will be a free app in the App Store. The app needs iOS 18 or later, or iPadOS 18 or later. Until then, use the browser version on a phone or a tablet.</p>
<a class="icl-button icl-button--ghost" href="guide/iphone/">About the iPhone and iPad build</a>
</li>
</ul>
<p>There is no Android app yet. Phones can use the browser version.</p>
<p>The latest version is 1.0.0-rc.3, of 17 December 2026. It is a release candidate for 1.0. <a href="whats-new/">What's new</a> &middot; <a href="features/#good-to-know">Good to know before you start</a></p>
</div></section>
