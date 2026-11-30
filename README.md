# Board Game Score Assistant (Ctrl + Team)

A small program in C that keeps the score for board and card games. Instead of coding every game separately, there is one scoring rule that can be configured: Blackjack, Uno, 7 Wonders and the others are just presets of that rule, and the Custom mode lets you describe your own game.

We made it in a team of four for our software engineering course (third year of the Computer Science degree at the University of Poitiers), using Git with merge requests, CMake and GoogleTest.

## What it does

- Choose a game from the list or describe your own one
- Add the players and enter the points round after round
- Undo the last entry if someone made a mistake
- See the ranking at any time and at the end of the game
- Save a game and resume it later (SQLite)

## The team

- **Marwane El Fadily:** the core of the assistant. `runAssistant`, which starts the program and runs the main loop, and the state machine behind it (menu, rule choice, adding players, the game itself, end of game). Also the ranking, with its sorting and its unit tests.
- **Adnane Serrai:** the configurable scoring rule, user input, the Custom mode, the CMake setup and the GitLab pipeline.
- **Samuel Festal:** the game turns and the players.
- **Khaled El Zaatari:** the history with undo, saving and resuming with SQLite, and their tests.

## Build and run

```bash
cmake -S . -B build
cmake --build build
./build/game_assistant
```

Run the tests:

```bash
ctest --test-dir build --output-on-failure
```

GoogleTest is downloaded automatically the first time if it is not installed. You can skip the tests with `-DASSISTANT_BUILD_TESTS=OFF`.

## Project layout

```
include/   headers
src/       sources
tests/     unit tests (GoogleTest)
```

The core of the program has no input or output. It is built as a static library (`core`) used by both the program and the tests.

## About this repository

The project was first hosted on our university GitLab. The whole commit history is kept here, with the original commit messages in French.

The code itself (identifiers, comments, messages shown to the user, file names and tests) has been translated to English. Games saved with the French version cannot be loaded, because the database tables and columns were renamed.
