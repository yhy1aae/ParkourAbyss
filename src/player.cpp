// player.cpp - handles the player (Person A).

#include "player.h"

void InitPlayer(Player& player, Vector2 start) {
    player.body = { start.x, start.y, PLAYER_WIDTH, PLAYER_HEIGHT };
    player.velocity = { 0.0f, 0.0f };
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
