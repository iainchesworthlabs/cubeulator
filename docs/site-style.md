# Writing the site pages

The pages of the company site (the home page, Features, FAQ, Privacy, Support, What's new, Accessibility, Press) and the
user guide (`docs/guide/`) are written in Simplified Technical English, ASD-STE100. The text
of the app and the App Store text use the same rules. This page is the short form of the rules. It is not the
specification. We used Issue 9 of the specification (January 2025) and its dictionary. Get them free from ASD
(<https://www.asd-ste100.org/>). They are ASD's copyright. Do not put the PDF, or a word list copied from it, in this
repository.

This page is for the people who work on Cubeulator, so it is not published (`exclude_docs` in `mkdocs.yml`).

## The rules we apply

Sentences

- A sentence in a procedure (a numbered step) has 20 words or fewer. Any other sentence has 25 words or fewer.
- One instruction in each sentence. Start it with the verb: "Hold the cube square to the camera."
- A paragraph has 6 sentences or fewer. It starts with its topic sentence. One topic for each paragraph.
- Put a warning or a caution before the step it is about.
- Use a list for a series of steps, and for a series of 3 or more items.
- Do not use a semicolon. Write 2 sentences. Avoid brackets: if the words in the brackets are needed, write them as a
  sentence. A bracket is allowed for a unit, a key or a short example, such as "(Ctrl+Shift+D)".
- Do not use a contraction ("it's", "doesn't"), "e.g.", "i.e.", "etc.", "and/or", "via" or an em dash.
- Write the numbers as digits.

Words

- Use a word in one meaning only. Use one word for one thing for the whole site. Do not change "side" to "face" to
  avoid repeating it.
- Use a simple word. Do not use an idiom, a figure of speech, a joke or a word of emphasis ("simply", "just",
  "actually", "very", "a little", "half-way", "on its own").
- Do not use a verb as a noun, or a noun as a verb, when a plain word is possible.
- Use no more than 3 nouns in a row. "Camera permission screen" is the limit.
- Use the article: "the", "a", "an". Do not drop it.
- Use "can" for what is possible, "must" for what is necessary and "will" for the future. Do not use "may",
  "might", "should", "could" or "would" for these.
- Do not use "please" or "just".

Verbs

- Use the simple present for what is true, the simple past for what happened and "will" for what is to come.
- Do not use the progressive ("is reading") or the perfect ("has read") forms. Do not use a verb with "-ing" as a
  verb form. A technical name with "-ing" ("Scanning a cube") is a name and is allowed as a heading.
- Use the active voice. Write "The camera reads the side", not "The side is read by the camera". In a procedure
  the passive voice is not allowed. In a description, use it only when the agent is not known or does not matter.
- Do not use a phrasal verb when a single word does the same work.

Clarity

- Repeat the noun when a pronoun could mean two things.
- Use "if" for a condition and "when" for a time. Put the condition first.
- Say what the reader will see or do. Do not say what the app is "trying" to do.

## What the rules do not change

- A **technical name** stays as it is: Cubeulator, Rubik's Cube, CFOP, WebAssembly, TestFlight, GitHub, Qt Quick 3D,
  the names of keys and the names of the moves (R, U', Rw).
- A **label on a screen** is quoted as the app shows it, in the same case, in bold or in italics as the page does
  today. The text of the app is in `docs/design/strings.json`. When a label changes there, change it on the pages also.
- A **message of a different product** is quoted as that product shows it, for example "Windows protected your PC".
- A **fact** is not changed: a number, a version, a date, a licence name, a limit or a promise. A rewrite that
  changes a fact is a fault, and so is one that adds a fact the page did not state.
- The **page structure** is not changed: the front matter keys, the HTML classes, the picture markup (`width`,
  `height` and `alt` of at least 10 characters), the links and the order of the headings. A heading is a link target.
  Change its words only if every link to its anchor changes with it (`mkdocs build --strict` fails on a broken
  anchor).
- The **spelling is Australian English** (`lang="en-AU"`, "colour", "recognise"). The text of the pages and the text of
  the app agree on this.
- A **picture's alt text** is text: write it by the same rules, in a full sentence of 10 characters or more.

## Words of this project

The dictionary lets a project add its technical nouns and technical verbs. These are ours:

- Nouns for the cube: side, sticker, centre, corner, edge piece, layer, move, turn, stage, scramble, notation, solution,
  and the names of the moves and the stages.
- Nouns for the app: scan, camera, screen, button, chip, lesson, drill, history, settings, and the usual words for
  computers, such as browser, download, licence and signature.
- Verbs: scan, solve, scramble, paint, tap, drag, press, type, paste, download, install, upload, sign, verify, host.

Use the same word each time for the same thing. On these pages, a person selects an item, examines the colours and does
the turns. The cube agrees with the picture, or it is different. A colour, a side or a direction is correct or
incorrect. A number that is not accurate is approximate. A version is newer, not later.

A heading that changed for this keeps its old anchor, for example `## Limits { #what-is-not-here-yet }`.

## Check

`python tools/ci/check_site_pages.py` builds the site and checks its structure. It does not check the language.
No script here can compare the words with the STE dictionary, because the dictionary is not in the repository. For new
text, a writer or a reviewer does this with their copy of the dictionary. ASD does not certify a checker program or a
text, so do not write that a text has a certificate.
