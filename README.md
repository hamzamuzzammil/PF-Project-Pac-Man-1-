# NINJA TURTLES - Pac-Man

A Pac-Man game written in C++ with SFML 3, with a Teenage Mutant Ninja Turtles theme. Made for **CS1002 Programming Fundamentals** (Semester Project, Fall 2026) at FAST-NUCES Lahore.

![Game screenshot](screenshots/gameplay.png)

## Team: NINJA TURTLES

| Name | Roll No. |
|---|---|
| Rehan Khan | 26L-0526 |
| Hamza Muzzammil | 26L-0527 |
| Faizan Ali | 26L-0516 |

## Controls

| Where | Key | What it does |
|---|---|---|
| Menu | `W` / `S` or `Up` / `Down` | Move the highlighted option |
| Menu | `Enter` | Choose New Game, Continue or Exit |
| Playing | Arrow keys or `W` `A` `S` `D` | Choose a direction (the player keeps moving without a held key) |
| Playing | `Esc` | Save the game and go back to the menu |
| Game over / You win | `Enter` | Back to the menu |

## How to play

- Eat all the pizza slices to win.
- A pizza slice gives **10** points. A mutagen canister (power pellet) gives **50** points.
- You start with **3 lives**. Each life is shown as a different turtle in the top bar.
- Four Foot Clan villains chase you. If a normal villain catches you, you lose a life and everyone goes back to the start. The score and eaten pellets stay.
- After a mutagen canister, all villains turn blue for **5 seconds**. Blue villains are slower and move randomly. Touching one gives **200** points and sends it back to its start cell. Eating another canister while they are blue restarts the 5 seconds.
- Lose all 3 lives and it is game over.

## Features

- Menu with New Game, Continue and Exit
- Four ghosts: two chase the player (the purple and grey villains), two wander randomly (ties between equal directions are decided in the order up, left, down, right)
- Ghosts never turn back unless they are in a dead end
- Catching works for both cases: same cell and swapping places
- Blue mode (5 seconds, slower, random movement, 200 points per ghost)
- Save and continue: `Esc` saves to `savegame.txt`, Continue loads it. A finished game empties the save, so it cannot be continued.
- "maze.txt not found" message in the window if the maze file is missing
- Score and lives shown in the top bar

## How to run

### Requirements

- Windows with Visual Studio (C++17 or newer)
- [SFML 3.x](https://www.sfml-dev.org/download/) (the code uses the SFML 3 API, so SFML 2.x will not compile)

### Steps

1. Clone the repo:
   ```
   git clone <repo-link>
   ```
2. Create a Visual Studio C++ project and add the game's `.cpp` file to it.
3. Point the project to SFML: add SFML's `include` folder under *C/C++ > Additional Include Directories* and its `lib` folder under *Linker > Additional Library Directories*.
4. Under *Linker > Input > Additional Dependencies* add `sfml-graphics.lib`, `sfml-window.lib` and `sfml-system.lib` (use the `-d` versions for Debug).
5. Copy the SFML `.dll` files from SFML's `bin` folder next to the built `.exe`.
6. Make sure `maze.txt` is in the folder the game runs from (the working directory). Without it the game only shows "maze.txt not found".
7. Build and run.

The game loads **Arial** and **Impact** from `C:/Windows/Fonts/` (it falls back to Arial Black if Impact is missing), so no font files need to be copied.

## Maze file format (`maze.txt`)

The first line holds the number of rows and columns. The maze is then written one row per line, with no spaces:

| Character | Meaning |
|---|---|
| `#` | Wall |
| `.` | Pellet (pizza) |
| `o` | Power pellet (mutagen) |
| `-` | Empty cell |
| `P` | Player start |
| `G` | Ghost start (the first four `G` cells are used, top to bottom, left to right) |

The window is fixed at 570 x 680 pixels, which fits a maze of 21 rows and 19 columns with a 50 pixel top bar.

## Game values

| What | Value |
|---|---|
| Cell size | 30 x 30 pixels |
| Player speed | 1 cell every 8 frames |
| Ghost speed | 1 cell every 10 frames |
| Blue ghost speed | 1 cell every 16 frames |
| Blue mode length | 5 seconds (300 frames at 60 FPS) |
| Starting lives | 3 |

## Files

| File | What it is |
|---|---|
| Game source (`.cpp`) | The whole game |
| `maze.txt` | The maze the game loads |
| `savegame.txt` | Created by the game when you press `Esc`. Not part of the repo. |

## Course

CS1002 Programming Fundamentals, FAST-NUCES Lahore, Fall 2026.
