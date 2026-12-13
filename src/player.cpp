// player.cpp - handles the player (Person A).

#include "player.h"
#include <vector>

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

// ---- Step 5: collisions ----
// The player moves on one axis at a time. After each move, anything solid it now
// overlaps pushes it back out, on that same axis. Doing x and y separately is
// what lets you slide along a wall or walk along a floor without getting stuck.

// Everything the player can't go through: platforms, walls and closed doors.
static std::vector<Rectangle> SolidsIn(const Level& level) {
    std::vector<Rectangle> solids = level.platforms;
    for (const Door& door : level.doors) {
        if (!door.open) {
            solids.push_back(door.rect);
        }
    }
    return solids;
}

// After moving sideways: ran into something? Stop against its side.
static void SolveCollisionsX(Player& player, const std::vector<Rectangle>& solids) {
    for (const Rectangle& solid : solids) {
        if (!CheckCollisionRecs(player.body, solid)) {
            continue;
        }
        if (player.velocity.x > 0) {                       // moving right: hit its left side
            player.body.x = solid.x - player.body.width;
        } else if (player.velocity.x < 0) {                // moving left: hit its right side
            player.body.x = solid.x + solid.width;
        }
        player.velocity.x = 0;
    }
}

// After moving up or down: landed on something, or bumped your head?
static void SolveCollisionsY(Player& player, const std::vector<Rectangle>& solids) {
    player.onGround = false;
    for (const Rectangle& solid : solids) {
        if (!CheckCollisionRecs(player.body, solid)) {
            continue;
        }
        if (player.velocity.y > 0) {                       // falling: stand on top of it
            player.body.y = solid.y - player.body.height;
            player.onGround = true;
        } else if (player.velocity.y < 0) {                // going up: head hits its bottom
            player.body.y = solid.y + solid.height;
        }
        player.velocity.y = 0;
    }
}

// Is something solid right against the player's side? -1 = left, 1 = right, 0 = no.
// The wall-jump in step 6 uses this.
static int FindWallSide(const Player& player, const std::vector<Rectangle>& solids) {
    const Rectangle& b = player.body;
    Rectangle leftStrip  = { b.x - 1, b.y, 1, b.height };      // 1 px just left of the player
    Rectangle rightStrip = { b.x + b.width, b.y, 1, b.height }; // 1 px just right of it
    for (const Rectangle& solid : solids) {
        if (CheckCollisionRecs(leftStrip, solid))  return -1;
        if (CheckCollisionRecs(rightStrip, solid)) return 1;
    }
    return 0;
}

void UpdatePlayer(Player& player, const Level& level, float dt) {
    std::vector<Rectangle> solids = SolidsIn(level);

    MoveSideways(player, dt);              // step 3: moves body.x
    SolveCollisionsX(player, solids);      // step 5
    JumpAndFall(player, dt);               // step 4: moves body.y
    SolveCollisionsY(player, solids);      // step 5: also finds onGround
    player.wallSide = FindWallSide(player, solids);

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
