// enemy.cpp - handles enemies.

#include "enemy.h"

Enemy MakeEnemy(float x, float y, float leftX, float rightX) {
    Enemy enemy;
    enemy.body = { x, y, ENEMY_SIZE, ENEMY_SIZE };
    enemy.speed = 100.0f;
    enemy.leftX = leftX;
    enemy.rightX = rightX;
    return enemy;
}

void UpdateEnemy(Enemy& enemy, float dt) {
    // TODO: move body.x by speed * dt, and turn around (speed = -speed)
    //       when it passes leftX, or when its right edge passes rightX.
}

void DrawEnemy(const Enemy& enemy) {
    DrawRectangleRec(enemy.body, MAROON);
    // Two eyes, so it reads as an enemy and not a block.
    DrawCircle((int)enemy.body.x + 10, (int)enemy.body.y + 12, 4, YELLOW);
    DrawCircle((int)enemy.body.x + 22, (int)enemy.body.y + 12, 4, YELLOW);
}
