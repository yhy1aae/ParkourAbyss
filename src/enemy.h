#pragma once
// enemy.h - enemies that patrol back and forth. Touching one costs a life.

#include "raylib.h"

const float ENEMY_SIZE = 32.0f;     // a walker is a 32 x 32 block
const float BAT_WIDTH = 32.0f;
const float BAT_HEIGHT = 20.0f;

struct Enemy {
    Rectangle body;
    float speed;     // pixels per second; negative = moving left
    float leftX;     // it patrols between leftX and rightX (its right edge stops at rightX)
    float rightX;
    bool flying;     // true = a bat that flies in the air, false = a walker on the ground
};

// A walker with its top-left corner at (x, y), patrolling between leftX and rightX.
Enemy MakeEnemy(float x, float y, float leftX, float rightX);
// A bat flying at height y, patrolling between leftX and rightX.
Enemy MakeBat(float x, float y, float leftX, float rightX);

void UpdateEnemy(Enemy& enemy, float dt);
void DrawEnemy(const Enemy& enemy);
