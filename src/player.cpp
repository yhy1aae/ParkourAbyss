#include "player.h"
#include <vector>

const float MOVE_SPEED       = 300.0f;
const float GRAVITY          = 1800.0f;
const float FALL_GRAVITY     = 1.4f;
const float MAX_FALL_SPEED   = 900.0f;
const float JUMP_SPEED       = 700.0f;
const float JUMP_CUT         = 0.5f;
const int   MAX_JUMPS        = 2;
const float DASH_SPEED       = 900.0f;
const float DASH_TIME        = 0.15f;
const float DASH_COOLDOWN    = 0.45f;
const float WALL_SLIDE_SPEED = 120.0f;
const float WALL_JUMP_PUSH   = 350.0f;
const float WALL_JUMP_TIME   = 0.15f;
const float COYOTE_TIME      = 0.08f;
const float JUMP_BUFFER_TIME = 0.10f;
const float SQUASH_TIME      = 0.12f;

void InitPlayer(Player& player, Vector2 start) {
    player = Player{};
    player.body = { start.x, start.y, PLAYER_WIDTH, PLAYER_HEIGHT };
}

static bool JumpPressed()  { return IsKeyPressed(KEY_SPACE)  || IsKeyPressed(KEY_UP); }
static bool JumpReleased() { return IsKeyReleased(KEY_SPACE) || IsKeyReleased(KEY_UP); }
static bool JumpHeld()     { return IsKeyDown(KEY_SPACE)     || IsKeyDown(KEY_UP); }
static bool DashPressed()  { return IsKeyPressed(KEY_LEFT_SHIFT) || IsKeyPressed(KEY_RIGHT_SHIFT); }

static void MoveSideways(Player& player, float dt) {
    int direction = 0;
    if (IsKeyDown(KEY_LEFT) || IsKeyDown(KEY_A))  direction -= 1;
    if (IsKeyDown(KEY_RIGHT) || IsKeyDown(KEY_D)) direction += 1;

    if (player.dashCooldown > 0) {
        player.dashCooldown -= dt;
    }
    if (DashPressed() && player.canDash && player.dashCooldown <= 0) {
        if (direction != 0) {
            player.facing = direction;
        }
        player.dashTimer = DASH_TIME;
        player.dashCooldown = DASH_COOLDOWN;
        player.canDash = false;
        player.wallJumpTimer = 0;
    }

    if (player.dashTimer > 0) {
        player.dashTimer -= dt;
        player.velocity.x = player.facing * DASH_SPEED;
    } else if (player.wallJumpTimer > 0) {
        player.wallJumpTimer -= dt;
    } else {
        player.velocity.x = direction * MOVE_SPEED;
        if (direction != 0) {
            player.facing = direction;
        }
    }

    player.body.x += player.velocity.x * dt;
}

static void JumpAndFall(Player& player, float dt) {
    if (JumpPressed()) {
        player.jumpBuffer = JUMP_BUFFER_TIME;
    }

    if (player.jumpBuffer > 0) {
        bool canGroundJump = player.onGround || player.coyoteTimer > 0;
        bool jumped = true;

        if (!canGroundJump && player.wallSide != 0) {
            player.velocity.y = -JUMP_SPEED;
            player.velocity.x = -player.wallSide * WALL_JUMP_PUSH;
            player.facing = -player.wallSide;
            player.wallJumpTimer = WALL_JUMP_TIME;
            player.jumpsLeft = MAX_JUMPS - 1;
        } else if (player.jumpsLeft > 0) {
            player.velocity.y = -JUMP_SPEED;
            player.jumpsLeft--;
        } else {
            jumped = false;
        }

        if (jumped) {
            player.jumpBuffer = 0;
            player.coyoteTimer = 0;
            player.dashTimer = 0;
            if (!JumpHeld()) {
                player.velocity.y *= JUMP_CUT;
            }
        } else {
            player.jumpBuffer -= dt;
        }
    }

    if (JumpReleased() && player.velocity.y < 0) {
        player.velocity.y *= JUMP_CUT;
    }

    if (player.dashTimer > 0) {
        player.velocity.y = 0;
        return;
    }

    float gravity = GRAVITY;
    if (player.velocity.y > 0) {
        gravity *= FALL_GRAVITY;
    }
    player.velocity.y += gravity * dt;
    float topSpeed = MAX_FALL_SPEED;
    if (player.wallSide != 0 && !player.onGround) {
        topSpeed = WALL_SLIDE_SPEED;
    }
    if (player.velocity.y > topSpeed) {
        player.velocity.y = topSpeed;
    }

    player.body.y += player.velocity.y * dt;
}

static void RefillOnLanding(Player& player, float dt) {
    if (player.onGround) {
        player.jumpsLeft = MAX_JUMPS;
        player.canDash = true;
        player.coyoteTimer = COYOTE_TIME;
    } else {
        player.coyoteTimer -= dt;
        if (player.coyoteTimer <= 0 && player.jumpsLeft == MAX_JUMPS) {
            player.jumpsLeft = MAX_JUMPS - 1;
        }
    }
}

static std::vector<Rectangle> SolidsIn(const Level& level) {
    std::vector<Rectangle> solids = level.platforms;
    for (const Door& door : level.doors) {
        if (!door.open) {
            solids.push_back(door.rect);
        }
    }
    return solids;
}

static void SolveCollisionsX(Player& player, const std::vector<Rectangle>& solids) {
    for (const Rectangle& solid : solids) {
        if (!CheckCollisionRecs(player.body, solid)) {
            continue;
        }
        if (player.velocity.x > 0) {
            player.body.x = solid.x - player.body.width;
        } else if (player.velocity.x < 0) {
            player.body.x = solid.x + solid.width;
        }
        player.velocity.x = 0;
    }
}

static void SolveCollisionsY(Player& player, const std::vector<Rectangle>& solids) {
    player.onGround = false;
    for (const Rectangle& solid : solids) {
        if (!CheckCollisionRecs(player.body, solid)) {
            continue;
        }
        if (player.velocity.y > 0) {
            player.body.y = solid.y - player.body.height;
            player.onGround = true;
        } else if (player.velocity.y < 0) {
            player.body.y = solid.y + solid.height;
        }
        player.velocity.y = 0;
    }
}

static bool CoversStrip(const Rectangle& solid, const Rectangle& strip) {
    return CheckCollisionRecs(strip, solid) &&
           solid.y <= strip.y && solid.y + solid.height >= strip.y + strip.height;
}

static int FindWallSide(const Player& player, const std::vector<Rectangle>& solids) {
    const Rectangle& b = player.body;
    const float inset = 8.0f;
    Rectangle leftStrip  = { b.x - 1, b.y + inset, 1, b.height - 2 * inset };
    Rectangle rightStrip = { b.x + b.width, b.y + inset, 1, b.height - 2 * inset };
    for (const Rectangle& solid : solids) {
        if (CoversStrip(solid, leftStrip))  return -1;
        if (CoversStrip(solid, rightStrip)) return 1;
    }
    return 0;
}

void UpdatePlayer(Player& player, const Level& level, float dt) {
    std::vector<Rectangle> solids = SolidsIn(level);
    bool wasOnGround = player.onGround;

    MoveSideways(player, dt);
    SolveCollisionsX(player, solids);
    JumpAndFall(player, dt);
    SolveCollisionsY(player, solids);
    player.wallSide = FindWallSide(player, solids);
    RefillOnLanding(player, dt);

    if (player.onGround && !wasOnGround) {
        player.squashTimer = SQUASH_TIME;
    } else if (player.squashTimer > 0) {
        player.squashTimer -= dt;
    }
}

void DrawPlayer(const Player& player) {
    Rectangle b = player.body;

    if (player.squashTimer > 0) {
        float grow = 8.0f * (player.squashTimer / SQUASH_TIME);
        b = { b.x - grow / 2, b.y + grow, b.width + grow, b.height - grow };
    }

    Color color = SKYBLUE;
    if (player.dashTimer > 0) {
        color = WHITE;
    } else if (!player.canDash || player.dashCooldown > 0) {
        color = Color{ 70, 120, 170, 255 };
    }
    DrawRectangleRec(b, color);
    DrawRectangleLinesEx(b, 2, DARKBLUE);

    Vector2 eye = { b.x + b.width / 2 + player.facing * 7, b.y + 14 };
    DrawCircleV(eye, 5, WHITE);
    DrawCircleV({ eye.x + player.facing * 2, eye.y }, 2, BLACK);
}
