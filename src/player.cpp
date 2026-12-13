// player.cpp - handles the player (Person A).

#include "player.h"

// ---- Tuning: change these numbers to change how the player feels ----
const float MOVE_SPEED       = 300.0f;   // running speed (pixels per second)
const float GRAVITY          = 1800.0f;  // how fast falling speeds up (pixels per second, per second)
const float MAX_FALL_SPEED   = 900.0f;   // falling never gets faster than this
const float JUMP_SPEED       = 700.0f;   // upward speed when a jump starts (~136 px high)
const int   MAX_JUMPS        = 2;        // 2 = jump + double jump
const float DASH_SPEED       = 900.0f;   // sideways speed during a dash
const float DASH_TIME        = 0.15f;    // how long a dash lasts (seconds)
const float WALL_SLIDE_SPEED = 120.0f;   // max falling speed while sliding down a wall
const float WALL_JUMP_PUSH   = 350.0f;   // sideways speed away from the wall on a wall-jump
const float WALL_JUMP_TIME   = 0.15f;    // how long that push can't be cancelled (seconds)

void InitPlayer(Player& player, Vector2 start) {
    player = Player{};   // every field back to its starting value from player.h
    player.body = { start.x, start.y, PLAYER_WIDTH, PLAYER_HEIGHT };
}

void UpdatePlayer(Player& player, const Level& level, float dt) {
    // Step 3: move left and right (arrow keys or A/D): set velocity.x,
    //         then body.x += velocity.x * dt.
    // Step 4: gravity: velocity.y += GRAVITY * dt every frame, then
    //         body.y += velocity.y * dt. SPACE on the ground sets velocity.y
    //         to a negative jump speed.
    // Step 5: collisions with level.platforms and closed level.doors:
    //         move on x and push the player out of anything it overlaps,
    //         then do the same on y (that is also how you know onGround).
    // Step 6: double jump, dash (SHIFT) and wall-jump.
}

void DrawPlayer(const Player& player) {
    DrawRectangleRec(player.body, SKYBLUE);
}
