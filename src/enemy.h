#pragma once

#include "raylib.h"

const float ENEMY_SIZE = 32.0f;
const float BAT_WIDTH = 32.0f;
const float BAT_HEIGHT = 20.0f;

struct Enemy {
    Rectangle body;
    float speed;
    float leftX;
    float rightX;
    bool flying;
};

Enemy MakeEnemy(float x, float y, float leftX, float rightX);
Enemy MakeBat(float x, float y, float leftX, float rightX);

void UpdateEnemy(Enemy& enemy, float dt);
void DrawEnemy(const Enemy& enemy);
