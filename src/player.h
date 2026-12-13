#pragma once
// player.h - the player (Person A).

#include "raylib.h"
#include "level.h"

const float PLAYER_WIDTH = 32.0f;
const float PLAYER_HEIGHT = 48.0f;

// Everything the game needs to know about the player.
// The values after = are what a new player starts with (see InitPlayer).
struct Player {
    // Where the player is and how big: x, y = top-left corner, in pixels.
    Rectangle body = {};
    // How fast the player moves, in pixels per second (+x = right, +y = down).
    Vector2 velocity = {};

    int facing = 1;               // 1 = looking right, -1 = looking left    (steps 3, 6)

    bool onGround = false;        // standing on a platform this frame        (steps 4, 5)
    int jumpsLeft = 0;            // jumps left before landing again           (steps 4, 6)

    float dashTimer = 0.0f;       // > 0 while a dash is going on              (step 6)
    bool canDash = true;          // one dash per jump; back to true on landing (step 6)

    int wallSide = 0;             // touching a wall: -1 = left, 1 = right, 0 = none (steps 5, 6)
    float wallJumpTimer = 0.0f;   // > 0 just after a wall-jump, so holding the key
                                  // towards the wall can't cancel the push away (step 6)
};

void InitPlayer(Player& player, Vector2 start);
void UpdatePlayer(Player& player, const Level& level, float dt);
void DrawPlayer(const Player& player);
