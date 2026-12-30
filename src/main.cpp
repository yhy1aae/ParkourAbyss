#include "raylib.h"
#include "game.h"

int main() {
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Parkour Abyss");
    SetTargetFPS(60);

    Game game;
    InitGame(game);

    while (!WindowShouldClose()) {
        float dt = GetFrameTime();
        if (dt > 0.05f) {
            dt = 0.05f;
        }

        UpdateGame(game, dt);

        BeginDrawing();
        DrawGame(game);
        EndDrawing();
    }

    CloseWindow();
    return 0;
}
