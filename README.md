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

## Controls

| Key | Action |
|-----|--------|
| ← → or A D (Q D on a French AZERTY keyboard) | Move |
| SPACE or ↑ | Jump: tap for a small hop, hold for a full jump |
| SPACE again in the air | Double jump (one per jump; walking off a ledge leaves you only this one) |
| SPACE while touching a wall in the air | Wall-jump: up and away from the wall, and your double jump comes back. Keep wall-jumping to climb a wall |
| SHIFT | Dash in the direction you hold (or face): fast, straight, once per jump. The player turns white while dashing and darker when the dash is used up |
| — | Touching a wall in the air slides down it slowly |
| ENTER | Play again after a game over |
| ESC | Quit |

## Code structure

| File | What it does |
|------|--------------|
| `src/main.cpp` | Starts the game: opens the window and runs the loop |
| `src/player.cpp` | The player: movement, gravity, jumping, collisions, double jump, dash, wall-jump (Person A) |
| `src/level.cpp` | Builds the 5 rooms: platforms, spikes, switches, doors and the exit |
| `src/enemy.cpp` | Enemies that patrol back and forth |
| `src/game.cpp` | Game state: current room, 3 lives, timer and the best time in `besttime.txt` |

Each `.cpp` has a matching `.h` with its structs and functions. Look for
`TODO` comments to see what is still to do in each file.

## Progress

Player (Person A):

- [x] 1. Setup
- [x] 2. Structs
- [x] 3. Draw and move the player
- [x] 4. Gravity and jumping
- [x] 5. Collisions
- [x] 6. Double jump, dash and wall-jump

Rest of the game:

- [ ] Rooms 1–5 (room 1 is a test layout for now)
- [ ] Enemies patrol
- [ ] Spikes and enemies cost a life; game over at 0
- [ ] Switches open doors
- [ ] Exit leads to the next room; escaping the last room wins
- [ ] Best time saved to and loaded from `besttime.txt`
- [ ] Menus with raygui (optional)

## Hand-in

- Presentation with slides that include the GitHub link
- Upload to Moodle
- Target finish: around December 18
