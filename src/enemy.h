#pragma once
// enemy.h - enemies that patrol back and forth.

#include "raylib.h"

const float ENEMY_SIZE = 32.0f;

struct Enemy {
    Rectangle body;
    float speed;    // pixels per second; negative = moving left
    float leftX;    // it patrols between leftX and rightX
    float rightX;
};

// An enemy with its top-left corner at (x, y), patrolling between leftX and rightX.
Enemy MakeEnemy(float x, float y, float leftX, float rightX);
void UpdateEnemy(Enemy& enemy, float dt);
void DrawEnemy(const Enemy& enemy);
