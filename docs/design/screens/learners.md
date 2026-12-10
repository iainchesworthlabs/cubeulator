# Who's learning?

> [!NOTE]
> **Teaching mode, being built:** a placeholder (`LearnersScreen.qml`) with the title, **Back** and **Carry on**; no cards yet, and no
> control leads to it. The design is in
> [the teaching mode design](../teaching/README.md), and the packages that build
> it in [its plan](../teaching/plan.md).

Lane: experience. On a device several people share, each has a picture card, and finds their own place
by tapping it ([the design](../teaching/README.md#whos-learning)). It is not an account.

Entered from: **Learn** on Home. Two cards across on a phone's width; a row of large cards when wide.
The cards and their words are `learn.cards.*`.

## Parts

| part | component | string | objectName |
|---|---|---|---|
| Back | icon button | `common.back` | `learners.back` |
| Title | top bar title | `learn.cards.title` | `learners.title` |
| Carry on | primary button | `common.carryOn` | `learners.carryOn` |

## States

### `learners.cards`

A card for each person, and one for someone new. Back: to Home.
