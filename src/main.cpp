// main.cpp - starts the game.

#include "raylib.h"
#include "game.h"

int main() {
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Parkour Abyss");
    SetTargetFPS(60);

    Game game;
    InitGame(game);

    while (!WindowShouldClose()) {   // ESC or the window's X closes the game
        float dt = GetFrameTime();   // seconds since the last frame
        if (dt > 0.05f) {
            dt = 0.05f;  // a very long frame (e.g. while dragging the window)
                         // must not make the player fall through a platform
        }

        UpdateGame(game, dt);

        BeginDrawing();
        DrawGame(game);
        EndDrawing();
    }

    CloseWindow();
    return 0;
}
