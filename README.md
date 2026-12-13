# Parkour Abyss

A 2D cave platformer made in C++ with [raylib](https://www.raylib.com/).

You're trapped deep in a dark cave and need to get out. Jump, dash and climb
walls through 5 rooms while avoiding spikes and enemies. You only have 3 lives,
so escape as fast as you can and beat your best time.

## Build and run

raylib 6.2 is downloaded automatically the first time the project is built
(that needs internet once). You only need a C++ compiler and CMake.

- **CLion:** File → Open → this folder, then press Run (▶).
- **Visual Studio 2022:** File → Open → Folder…, pick this folder, choose
  `ParkourAbyss.exe` as the startup item, then press F5.
- **Command line**, with the compiler the raylib installer puts in `C:\raylib` (PowerShell):

  ```powershell
  $env:Path = "C:\raylib\w64devkit\bin;$env:Path"
  cmake -S . -B build -G "MinGW Makefiles"
  cmake --build build
  .\build\ParkourAbyss.exe
  ```

To build offline from your local raylib, add
`-DFETCHCONTENT_SOURCE_DIR_RAYLIB=C:/raylib/raylib` to the first `cmake` command
(in CLion: Settings → Build, Execution, Deployment → CMake → CMake options).

## How to play

Get through the 5 rooms to the **EXIT** without losing all 3 lives. Spikes and
enemies cost a life and send you back to the start of the room; the clock keeps
running. Touch an orange switch to open a door. Escape the last room to win:
your time is saved to `besttime.txt` if it beats your best.

| Room | Name | What it teaches |
|------|------|-----------------|
| 1 | The Way Out | Jumping, and a switch that opens the door to the exit |
| 2 | Double Jump | Ledges too high for one jump |
| 3 | The Gap | A spike pit too wide to jump: dash across |
| 4 | The Pillar | A pillar too tall to jump: wall-jump up it |
| 5 | Daylight | Everything together |

## Controls

| Key | Action |
|-----|--------|
| ENTER | Start (and play again after a game over or a win) |
| ← → or A D (Q D on a French AZERTY keyboard) | Move |
| SPACE or ↑ | Jump: tap for a small hop, hold for a full jump |
| SPACE again in the air | Double jump (one per jump; walking off a ledge leaves you only this one) |
| SPACE while touching a wall in the air | Wall-jump: up and away from the wall, and your double jump comes back. Keep wall-jumping to climb a wall |
| SHIFT | Dash in the direction you hold (or face): fast, straight, once per jump, with a short cooldown. The player turns white while dashing and darker until the dash is ready again |
| — | Touching a wall in the air slides down it slowly |
| P | Pause |
| ESC | Quit |

Jumping is forgiving: a jump pressed just after running off a ledge still counts,
and a jump pressed just before landing happens when you land.

## Code structure

| File | What it does |
|------|--------------|
| `src/main.cpp` | Starts the game: opens the window and runs the loop |
| `src/player.cpp` | The player: movement, gravity, jumping, collisions, double jump, dash, wall-jump (Person A) |
| `src/level.cpp` | Builds the 5 rooms: platforms, spikes, switches, doors, enemies and the exit |
| `src/enemy.cpp` | Enemies that patrol back and forth: walkers on the ground, bats in the air |
| `src/game.cpp` | Runs the game: title, pause, game over and win screens, lives, timer, switches, the exit and the best time in `besttime.txt` |

Each `.cpp` has a matching `.h` with its structs and functions.

## Progress

Player (Person A):

- [x] 1. Setup
- [x] 2. Structs
- [x] 3. Draw and move the player
- [x] 4. Gravity and jumping
- [x] 5. Collisions
- [x] 6. Double jump, dash and wall-jump

Rest of the game:

- [x] Rooms 1–5
- [x] Enemies patrol
- [x] Spikes and enemies cost a life; game over at 0
- [x] Switches open doors
- [x] Exit leads to the next room; escaping the last room wins
- [x] Best time saved to and loaded from `besttime.txt`
- [x] Title, pause, game over and win screens (drawn with raylib, no raygui needed)

## Hand-in

- Presentation with slides that include the GitHub link
- Upload to Moodle
- Target finish: around December 18
