// enemy.cpp - handles enemies.

#include "enemy.h"
#include <cmath>

const float WALKER_SPEED = 100.0f;   // pixels per second
const float BAT_SPEED = 140.0f;

Enemy MakeEnemy(float x, float y, float leftX, float rightX) {
    Enemy enemy;
    enemy.body = { x, y, ENEMY_SIZE, ENEMY_SIZE };
    enemy.speed = WALKER_SPEED;
    enemy.leftX = leftX;
    enemy.rightX = rightX;
    enemy.flying = false;
    return enemy;
}

Enemy MakeBat(float x, float y, float leftX, float rightX) {
    Enemy bat = MakeEnemy(x, y, leftX, rightX);
    bat.body.width = BAT_WIDTH;
    bat.body.height = BAT_HEIGHT;
    bat.speed = BAT_SPEED;
    bat.flying = true;
    return bat;
}

void UpdateEnemy(Enemy& enemy, float dt) {
    enemy.body.x += enemy.speed * dt;

    // Turn around at the ends of the patrol.
    if (enemy.body.x <= enemy.leftX) {
        enemy.body.x = enemy.leftX;
        enemy.speed = std::fabs(enemy.speed);              // now going right
    } else if (enemy.body.x + enemy.body.width >= enemy.rightX) {
        enemy.body.x = enemy.rightX - enemy.body.width;
        enemy.speed = -std::fabs(enemy.speed);             // now going left
    }
}

// raylib only draws a triangle whose corners go round counter-clockwise on screen.
// This puts the corners in that order, whatever order they come in.
static void DrawTriangleAnyOrder(Vector2 a, Vector2 b, Vector2 c, Color color) {
    float cross = (b.x - a.x) * (c.y - a.y) - (b.y - a.y) * (c.x - a.x);
    if (cross > 0) {
        DrawTriangle(a, c, b, color);
    } else {
        DrawTriangle(a, b, c, color);
    }
}

void DrawEnemy(const Enemy& enemy) {
    const Rectangle& b = enemy.body;
    float look = (enemy.speed > 0) ? 2.0f : -2.0f;         // eyes look where it is going

    if (enemy.flying) {
        // A bat: purple body with wings that flap.
        bool wingsUp = ((int)(GetTime() * 8.0) % 2) == 0;
        float wingY = wingsUp ? b.y - 8 : b.y + b.height + 4;
        Color wing = { 120, 60, 150, 255 };
        DrawTriangleAnyOrder({ b.x + 4, b.y + 8 }, { b.x - 10, wingY }, { b.x + 10, b.y + 12 }, wing);
        DrawTriangleAnyOrder({ b.x + b.width - 4, b.y + 8 }, { b.x + b.width - 10, b.y + 12 }, { b.x + b.width + 10, wingY }, wing);
        DrawRectangleRounded(b, 0.6f, 6, Color{ 150, 80, 190, 255 });
        DrawCircle((int)(b.x + 11 + look), (int)(b.y + 9), 3, YELLOW);
        DrawCircle((int)(b.x + 21 + look), (int)(b.y + 9), 3, YELLOW);
    } else {
        // A walker: a red block with two eyes.
        DrawRectangleRec(b, MAROON);
        DrawRectangleLinesEx(b, 2, Color{ 90, 10, 20, 255 });
        DrawCircle((int)(b.x + 10 + look), (int)(b.y + 12), 4, YELLOW);
        DrawCircle((int)(b.x + 22 + look), (int)(b.y + 12), 4, YELLOW);
    }
}
