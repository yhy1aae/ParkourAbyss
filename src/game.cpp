// game.cpp - runs the game loop, lives and timer.

#include "game.h"
#include <fstream>
#include <string>

const char* const BEST_TIME_FILE = "besttime.txt";

float LoadBestTime() {
    // TODO: open BEST_TIME_FILE with std::ifstream and read the number in it.
    //       Return 0 when the file does not exist yet.
    return 0.0f;
}

void SaveBestTime(float seconds) {
    // TODO: write seconds to BEST_TIME_FILE with std::ofstream.
}

// Puts the player at the start of room `room`.
static void LoadRoom(Game& game, int room) {
    game.room = room;
    game.level = BuildRoom(room);
    InitPlayer(game.player, game.level.playerStart);
}

void InitGame(Game& game) {
    game.lives = START_LIVES;
    game.timer = 0.0f;
    game.bestTime = LoadBestTime();
    game.gameOver = false;
    game.won = false;
    LoadRoom(game, 0);
}

void UpdateGame(Game& game, float dt) {
    // After a game over or a win, ENTER starts a new run.
    if (game.gameOver || game.won) {
        if (IsKeyPressed(KEY_ENTER)) {
            InitGame(game);
        }
        return;
    }

    game.timer += dt;

    UpdatePlayer(game.player, game.level, dt);
    for (Enemy& enemy : game.level.enemies) {
        UpdateEnemy(enemy, dt);
    }

    // TODO:
    //  - Touching a spike or an enemy: lose a life and restart the room
    //    (LoadRoom), or set gameOver when no lives are left.
    //  - Touching a switch: press it and open its door.
    //  - Touching level.exit: LoadRoom(game, game.room + 1), or after the
    //    last room set won and save the time if it beats bestTime.
    //  CheckCollisionRecs(a, b) tells you if two rectangles touch.
}

// Draws text centred horizontally on the screen.
static void DrawCentered(const char* text, int y, int size, Color color) {
    int width = MeasureText(text, size);
    DrawText(text, (SCREEN_WIDTH - width) / 2, y, size, color);
}

void DrawGame(const Game& game) {
    ClearBackground(Color{ 16, 14, 22, 255 });   // dark cave

    DrawLevel(game.level);
    for (const Enemy& enemy : game.level.enemies) {
        DrawEnemy(enemy);
    }
    DrawPlayer(game.player);

    // HUD
    DrawText(TextFormat("Room %d/%d", game.room + 1, ROOM_COUNT), 60, 16, 24, RAYWHITE);
    DrawText(TextFormat("Lives: %d", game.lives), 240, 16, 24, RAYWHITE);
    DrawText(TextFormat("Time: %.2f", game.timer), 400, 16, 24, RAYWHITE);
    if (game.bestTime > 0.0f) {
        DrawText(TextFormat("Best: %.2f", game.bestTime), 600, 16, 24, GOLD);
    }

    if (game.gameOver) {
        DrawCentered("GAME OVER", 280, 60, RED);
        DrawCentered("Press ENTER to try again", 360, 24, RAYWHITE);
    } else if (game.won) {
        DrawCentered("YOU ESCAPED!", 280, 60, GOLD);
        DrawCentered(TextFormat("Time: %.2f  -  press ENTER to play again", game.timer), 360, 24, RAYWHITE);
    }
}
