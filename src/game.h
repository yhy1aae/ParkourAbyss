#pragma once

#include "player.h"
#include "level.h"

const int START_LIVES = 3;

enum class GameState {
    Title,
    Playing,
    Paused,
    GameOver,
    Won
};

struct Game {
    GameState state = GameState::Title;
    Player player;
    Level level;
    int room = 0;
    int lives = START_LIVES;
    float timer = 0.0f;
    float bestTime = 0.0f;
    bool newBest = false;
    float bannerTimer = 0.0f;
    float hitFlash = 0.0f;
};

void InitGame(Game& game);
void StartRun(Game& game);
void LoadRoom(Game& game, int room);
void UpdateGame(Game& game, float dt);
void DrawGame(const Game& game);

float LoadBestTime();
void SaveBestTime(float seconds);
