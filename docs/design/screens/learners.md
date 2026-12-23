# Who wants to learn?

> [!NOTE]
> **Teaching mode, being built:** the cards, the three ways in and the menu on
> the path are built (`LearnersScreen.qml`, `LearnMenu.qml`), with the twelve
> pictures drawn by `LearnerPicture.qml`. The design is in
> [the teaching mode design](../teaching/README.md), and the packages that build
> it in [its plan](../teaching/plan.md).

Lane: experience. How a person gets back to their place. Nobody has an account:
on a device several people share, each has a picture card
([the design](../teaching/README.md#whos-learning)).

Entered from: **Learn** on Home, where the device and what is kept on it say so,
and from the menu on the path. The screen's own words are `learn.cards.*`.

## By device

It follows the device, not the window.

| device | opening Learn | the menu on the path offers |
|---|---|---|
| iPhone | The path. No cards, nothing to choose | **Start again** |
| iPad, Windows, Mac, Linux | The path the first time. Once a lesson is ticked or a picture picked, this screen | **Who wants to learn?**, **Add a person**, **Change the picture**, **Start again** |
| Web | Lesson one the first time. Coming back in the same browser, **Good to see you again** | **Add a person**, **Start again** |
| Web, once someone has added a person | This screen, with cards | As an iPad |

## Layout

One column that scrolls, under the top bar.

- Compact: two cards across.
- Expanded (720 and wider): a row of large cards, wrapping.
- With one card, or on **Good to see you again**, the buttons are under it, as wide as
  each other and at most 320.
- Picking a picture: three across on compact, six when expanded, the name box and
  the buttons under them.

## Parts

| part | component | string | objectName |
|---|---|---|---|
| Back | icon button | `common.back` | `learners.back` |
| Title | top bar title | `learn.cards.title`, `learn.cards.welcome`, `learn.cards.someoneNew`, `learn.cards.pickPicture` | `learners.title` |
| A person's card | card button: picture, name (the picture's name where none was given), the lesson they are up to | `learn.cards.card`, `learn.cards.card.finished`, `learn.cards.allDone`, `learn.cards.picture.*` | `learners.card1`, `learners.card2`, and so on |
| Remove, under a card | ghost button | `learn.cards.remove`, `learn.cards.remove.name` | `learners.remove1`, and so on |
| New person | card button with a plus | `learn.cards.someoneNew` | `learners.someoneNew` |
| Where they were, on the web | line | `learn.cards.welcome.upTo` | `learners.upTo` |
| Carry on | primary button | `common.carryOn` | `learners.carryOn` |
| Not me | secondary button, with one card | `learn.cards.notMe` | `learners.notMe` |
| Start from lesson 1 | secondary button, on the web | `learn.cards.startFresh` | `learners.startFresh` |
| The twelve pictures | a set of choices, each named | `learn.cards.picture.*` | `learners.picture0` to `learners.picture11` |
| Name | text box, at most 20 characters | `learn.cards.name` | `learners.name` |
| Done, Cancel | primary and secondary buttons | `common.done`, `common.cancel` | `learners.done`, `learners.cancel` |
| Remove this card? | dialog | `learn.cards.remove.title`, `learn.cards.remove.body`, `learn.cards.remove.keep`, `learn.cards.remove` | `learners.removeDialog` |
| Start from lesson 1? | dialog | `learn.cards.startFresh.title`, `learn.cards.startFresh.body`, `learn.cards.startFresh.keep`, `learn.cards.startFresh` | `learners.freshDialog` |

The pictures, by number: fox, frog, owl, cat, dog, rabbit, lion, penguin,
turtle, whale, bee, octopus. The chosen one has a heavy edge and a tick, so it
is not told by colour alone.

## The menu on the path

One button at the trailing end of the path's top bar. After a first tick, where
there are cards and the person has no picture of their own, it reads **Select a picture** and goes straight to picking one; backing out of that is not asked
about again until the app is next started. Otherwise it opens the menu, and shows
the person's name where they have a card of their own.

| part | component | string | objectName |
|---|---|---|---|
| The button | ghost button | `common.more`, `learn.cards.menu.name` | `learn.menu` |
| Select a picture | secondary button, in the button's place | `learn.cards.pickPicture` | `learn.pickPicture` |
| Who wants to learn? | menu item | `learn.cards.title` | `learn.menu.who` |
| Add a person | menu item | `learn.cards.addPerson` | `learn.menu.add` |
| Change the picture | menu item | `learn.cards.changePicture`, `learn.cards.pickPicture` | `learn.menu.picture` |
| Start again | menu item | `learn.cards.startAgain` | `learn.menu.startAgain` |
| Close | menu item | `common.close` | `learn.menu.close` |
| Start again? | dialog | `learn.cards.startAgain.title`, `learn.cards.startAgain.body`, `learn.cards.startAgain.keep`, `learn.cards.startAgain` | `learn.startAgainDialog` |

## What is kept

For each person: picture, name, the lessons ticked, the lesson last open and
whether read aloud is on. Up to 24 people. It stays on the device and is written
at every change.

- On a phone or a computer, in `learners.txt` in the app's data folder.
- In a browser, whose files do not survive a reload, in the browser's own
  storage (`QSettings`).
- The text is described in `cube/learner/learner.hpp`. Text that cannot be read
  is set aside, not written over, and the app starts as the first time.

## States

### `learners.cards`

A card for each person, and one for someone new. A card: to the path, as that
person. **New person**: `learners.picking`. Back: to Home.

### `learners.one`

One card, so there is nothing to choose. **Continue** or the card: to the path.
**Not me**: `learners.picking`, for a card of their own. Back: to Home.

### `learners.welcome-back`

On the web, before anyone has added a person: the one record there is, which is
never shown as a card. **Good to see you again**, the lesson they are up to, **Continue**
into that lesson and **Start from lesson 1**. Back: to Home.

### `learners.picking`

Pick one of twelve pictures; a name is optional. The title is **New person**
when adding a person and **Select a picture** for one's own card. **Done**: someone
new goes to their path. **Cancel** or Back: to where it was asked for, with
nothing changed.

### `learners.remove`

Asking before a card is removed, with what is ticked on it. **Keep it** is the
safe choice. Removing the last card leaves the app as the first time, on the
path.

### `learners.start-fresh`

Asking before the progress saved in the browser is forgotten. **Keep them**: back
to `learners.welcome-back`. **Start from lesson 1**: into lesson one.

### `learners.menu`

The menu, over the path, with what the table above gives this device. **Close**,
Esc, Back or a press outside it: the path.

### `learners.start-again`

Asking before every tick of the person learning is cleared. Their card stays.
Either answer: the path.
