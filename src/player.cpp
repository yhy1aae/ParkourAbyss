// player.cpp - handles the player (Person A).

#include "player.h"

// ---- Tuning: change these numbers to change how the player feels ----
const float MOVE_SPEED       = 300.0f;   // running speed (pixels per second)
const float GRAVITY          = 1800.0f;  // how fast falling speeds up (pixels per second, per second)
const float MAX_FALL_SPEED   = 900.0f;   // falling never gets faster than this
const float JUMP_SPEED       = 700.0f;   // upward speed when a jump starts (about 130 px high)
const float JUMP_CUT         = 0.5f;     // letting go of jump while rising keeps this much speed (short hop)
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

// Step 3: read the left/right keys and move sideways.
static void MoveSideways(Player& player, float dt) {
    int direction = 0;                                    // -1 = left, 1 = right, 0 = stand still
    if (IsKeyDown(KEY_LEFT) || IsKeyDown(KEY_A))  direction -= 1;
    if (IsKeyDown(KEY_RIGHT) || IsKeyDown(KEY_D)) direction += 1;

    player.velocity.x = direction * MOVE_SPEED;
    if (direction != 0) {
        player.facing = direction;                        // keep looking the way we last moved
    }

    player.body.x += player.velocity.x * dt;
}

// Jump keys: SPACE or the up arrow.
static bool JumpPressed()  { return IsKeyPressed(KEY_SPACE)  || IsKeyPressed(KEY_UP); }
static bool JumpReleased() { return IsKeyReleased(KEY_SPACE) || IsKeyReleased(KEY_UP); }

// Step 4: jumping, gravity and falling.
static void JumpAndFall(Player& player, float dt) {
    // Jump: only from the ground for now (the double jump comes in step 6).
    if (JumpPressed() && player.onGround) {
        player.velocity.y = -JUMP_SPEED;     // negative = up
        player.onGround = false;
    }

    // Let go of jump while still going up: lose some speed, so a tap is a small hop
    // and holding the key is a full jump.
    if (JumpReleased() && player.velocity.y < 0) {
        player.velocity.y *= JUMP_CUT;
    }

    // Gravity pulls down a little more every frame, up to a top falling speed.
    player.velocity.y += GRAVITY * dt;
    if (player.velocity.y > MAX_FALL_SPEED) {
        player.velocity.y = MAX_FALL_SPEED;
    }

    player.body.y += player.velocity.y * dt;
}

// TEMPORARY - delete this in step 5, when platforms and walls become solid.
// Until then the floor is the only thing to stand on, and the player stays on screen.
static void KeepInRoomForNow(Player& player) {
    if (player.body.x < 0) {
        player.body.x = 0;
    }
    if (player.body.x > SCREEN_WIDTH - player.body.width) {
        player.body.x = SCREEN_WIDTH - player.body.width;
    }

    const float floorTop = SCREEN_HEIGHT - 40.0f;   // every room's floor is 40 px thick (level.cpp)
    if (player.body.y + player.body.height >= floorTop) {
        player.body.y = floorTop - player.body.height;   // stand on top of the floor
        player.velocity.y = 0;
        player.onGround = true;
    } else {
        player.onGround = false;
    }
}

void UpdatePlayer(Player& player, const Level& level, float dt) {
    MoveSideways(player, dt);
    JumpAndFall(player, dt);
    KeepInRoomForNow(player);

    // Step 5: collisions with level.platforms and closed level.doors:
    //         move on x and push the player out of anything it overlaps,
    //         then do the same on y (that is also how you know onGround).
    // Step 6: double jump, dash (SHIFT) and wall-jump.
}

void DrawPlayer(const Player& player) {
    const Rectangle& b = player.body;
    DrawRectangleRec(b, SKYBLUE);
    DrawRectangleLinesEx(b, 2, DARKBLUE);

    // One eye on the side the player is facing, so you can see which way it looks.
    Vector2 eye = { b.x + b.width / 2 + player.facing * 7, b.y + 14 };
    DrawCircleV(eye, 5, WHITE);
    DrawCircleV({ eye.x + player.facing * 2, eye.y }, 2, BLACK);
}
