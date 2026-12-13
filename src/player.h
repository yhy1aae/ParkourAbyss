#pragma once
// player.h - the player (Person A).

#include "raylib.h"
#include "level.h"

const float PLAYER_WIDTH = 32.0f;
const float PLAYER_HEIGHT = 48.0f;

struct Player {
    Rectangle body;     // x, y = top-left corner; width and height in pixels
    Vector2 velocity;   // pixels per second (+x = right, +y = down)

    // Step 2: add what the moves need, for example:
    //   bool onGround;      // standing on a platform this frame
    //   int jumpsLeft;      // reset to 2 on the ground, for the double jump
    //   float dashTimer;    // > 0 while dashing
    //   int wallSide;       // -1 = wall on the left, 1 = on the right, 0 = none
};

void InitPlayer(Player& player, Vector2 start);
void UpdatePlayer(Player& player, const Level& level, float dt);
void DrawPlayer(const Player& player);
