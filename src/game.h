#pragma once
// game.h - the game state: current room, lives, timer and best time.

#include "player.h"
#include "level.h"

const int START_LIVES = 3;

struct Game {
    Player player;
    Level level;
    int room;          // 0 .. ROOM_COUNT - 1
    int lives;
    float timer;       // seconds since the run started
    float bestTime;    // 0 = no best time saved yet
    bool gameOver;     // out of lives
    bool won;          // escaped the last room
};

void InitGame(Game& game);               // starts a new run
void UpdateGame(Game& game, float dt);
void DrawGame(const Game& game);

float LoadBestTime();                    // reads besttime.txt, 0 if there is none
void SaveBestTime(float seconds);        // writes besttime.txt
