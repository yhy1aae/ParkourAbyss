#pragma once

#include "raylib.h"
#include "level.h"

const float PLAYER_WIDTH = 32.0f;
const float PLAYER_HEIGHT = 48.0f;

struct Player {
    Rectangle body = {};
    Vector2 velocity = {};

    int facing = 1;

    bool onGround = false;
    int jumpsLeft = 0;

    float dashTimer = 0.0f;
    bool canDash = true;
    float dashCooldown = 0.0f;

    int wallSide = 0;
    float wallJumpTimer = 0.0f;

    float coyoteTimer = 0.0f;
    float jumpBuffer = 0.0f;
    float squashTimer = 0.0f;
};

void InitPlayer(Player& player, Vector2 start);
void UpdatePlayer(Player& player, const Level& level, float dt);
void DrawPlayer(const Player& player);
