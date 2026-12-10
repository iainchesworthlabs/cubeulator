// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
// The page's half of the browser's Back button (back_web.cpp is the other).
//
// The app is one page, so without this the browser's Back leaves it from
// wherever the person is - or, where there is no page before this one, does
// nothing at all, and someone inside a lesson thinks they are stuck.
//
// An entry of our own goes on the history at the first press of anything (a
// browser skips one added before the person has touched the page). Back takes
// that entry off and the app is asked to go back a screen: if it did, the entry
// goes on again; if it was already home, the browser goes on where it was going.
//
// An Emscripten JS library (--js-library). A library is compiled by Emscripten,
// not run as written: the object below is serialised member by member, so
// nothing in it may close over a variable outside it.
mergeInto(LibraryManager.library, {
  cube_web_back_install__proxy: 'sync',
  cube_web_back_install: function () {
    var armed = false;
    var arm = function () {
      if (!armed) {
        window.history.pushState({ cubeulator: 'back' }, '');
        armed = true;
      }
    };
    window.addEventListener('pointerdown', arm, true);
    window.addEventListener('keydown', arm, true);
    window.addEventListener('popstate', function () {
      if (!armed) {
        return;
      }
      armed = false;
      var wentBack = 0;
      try {
        wentBack = _cube_web_back();
      } catch (error) {
        // A module that has failed cannot go anywhere: let the person leave.
        console.warn('Cubeulator: could not go back', error);
      }
      if (wentBack) {
        arm();
      } else {
        window.history.back();
      }
    });
  },
});
