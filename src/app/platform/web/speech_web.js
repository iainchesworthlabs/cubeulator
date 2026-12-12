// SPDX-FileCopyrightText: 2026 Iain Chesworth
// SPDX-License-Identifier: GPL-3.0-or-later
// The page's half of reading aloud in the browser (speech_web.cpp is the other).
//
// An Emscripten JS library (--js-library): the four functions at the bottom are
// the ones speech_web.cpp declares extern "C". speechSynthesis is the page's,
// so each is proxied to the browser's main thread.
//
// Only voices that speak on the device are used. A browser also offers voices
// that send the words away to a server to be spoken (`localService` false), and
// nothing a learner reads is sent anywhere. Where a language has no voice of the
// device's own, the app shows no speaker button.
//
// A library is compiled by Emscripten, not run as written: the object below is
// serialised member by member, so nothing in it may close over a variable
// outside it. State lives on `$CubeSpeech` itself.
mergeInto(LibraryManager.library, {
  $CubeSpeech: {
    // What is being said. Held here because Chrome can throw away an utterance
    // nothing else refers to, and then never says that it has ended.
    held: [],

    text: function (pointer, length) {
      // slice(): TextDecoder refuses a view onto shared memory.
      return new TextDecoder().decode(HEAPU8.slice(pointer, pointer + length));
    },

    voices: function () {
      return window.speechSynthesis.getVoices().filter(function (voice) {
        return voice.localService;
      });
    },

    // Chrome falls silent after some fifteen seconds of one utterance, so a
    // lesson is said a sentence at a time. The ends of a sentence: . ! ? and
    // their Japanese, Chinese and Arabic forms, and a new line.
    sentences: function (text) {
      var found = text.match(/[^.!?。！？؟\n]+[.!?。！？؟]*/g);
      return (found || []).map(function (sentence) {
        return sentence.trim();
      }).filter(function (sentence) {
        return sentence.length > 0;
      });
    },
  },

  cube_web_speech_watch__proxy: 'sync',
  cube_web_speech_watch: function () {
    if (!window.speechSynthesis || typeof window.SpeechSynthesisUtterance !== 'function') {
      return 0;
    }
    // Some browsers start with an empty list and fill it a moment later.
    window.speechSynthesis.onvoiceschanged = function () {
      _cube_web_speech_changed();
    };
    // A browser can go on talking after its page has gone.
    window.addEventListener('pagehide', function () {
      window.speechSynthesis.cancel();
    });
    return 1;
  },

  cube_web_speech_voices__deps: ['$CubeSpeech'],
  cube_web_speech_voices__proxy: 'sync',
  cube_web_speech_voices: function () {
    var voices = CubeSpeech.voices();
    // The browser's own choice first, so that it wins among equals.
    voices.sort(function (a, b) {
      return (b.default ? 1 : 0) - (a.default ? 1 : 0);
    });
    var lines = voices.map(function (voice) {
      return voice.lang + '\t' + voice.voiceURI;
    }).join('\n');
    var bytes = new TextEncoder().encode(lines);
    HEAPU8.set(bytes, _cube_web_speech_buffer(bytes.length));
    return bytes.length;
  },

  cube_web_speech_say__deps: ['$CubeSpeech'],
  cube_web_speech_say__proxy: 'sync',
  cube_web_speech_say: function (utterance, voicePointer, voiceLength, textPointer, textLength) {
    var id = CubeSpeech.text(voicePointer, voiceLength);
    var voice = CubeSpeech.voices().find(function (candidate) {
      return candidate.voiceURI === id;
    });
    var done = function () {
      _cube_web_speech_done(utterance);
    };
    window.speechSynthesis.cancel();
    CubeSpeech.held = (voice ? CubeSpeech.sentences(CubeSpeech.text(textPointer, textLength)) : [])
      .map(function (sentence) {
        var spoken = new SpeechSynthesisUtterance(sentence);
        spoken.voice = voice;
        spoken.lang = voice.lang;
        spoken.onerror = done;
        return spoken;
      });
    if (CubeSpeech.held.length === 0) {
      done();
      return;
    }
    CubeSpeech.held[CubeSpeech.held.length - 1].onend = done;
    CubeSpeech.held.forEach(function (spoken) {
      window.speechSynthesis.speak(spoken);
    });
  },

  cube_web_speech_stop__proxy: 'sync',
  cube_web_speech_stop: function () {
    window.speechSynthesis.cancel();
  },
});
