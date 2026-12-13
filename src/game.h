#pragma once
// game.h - the game state: which screen is showing, the current room, lives,
// timer and best time.

#include "player.h"
#include "level.h"

const int START_LIVES = 3;

// Which screen the game is on.
enum class GameState {
    Title,      // the start screen
    Playing,
    Paused,     // P pauses and unpauses
    GameOver,   // out of lives
    Won         // escaped the last room
};

struct Game {
    GameState state = GameState::Title;
    Player player;
    Level level;
    int room = 0;              // 0 .. ROOM_COUNT - 1
    int lives = START_LIVES;
    float timer = 0.0f;        // seconds since the run started (stops while paused)
    float bestTime = 0.0f;     // 0 = no best time saved yet
    bool newBest = false;      // this run beat the best time
    float bannerTimer = 0.0f;  // > 0: the room's name is showing
    float hitFlash = 0.0f;     // > 0: the screen flashes red after losing a life
};

void InitGame(Game& game);               // loads the best time and shows the title screen
void StartRun(Game& game);               // a new run: 3 lives, timer at 0, room 1
void LoadRoom(Game& game, int room);     // puts the player at the start of a room
void UpdateGame(Game& game, float dt);
void DrawGame(const Game& game);

float LoadBestTime();                    // reads besttime.txt, 0 if there is none
void SaveBestTime(float seconds);        // writes besttime.txt
