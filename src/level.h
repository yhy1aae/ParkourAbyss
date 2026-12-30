#pragma once

#include <vector>
#include "raylib.h"
#include "enemy.h"

const int SCREEN_WIDTH = 1280;
const int SCREEN_HEIGHT = 720;
const int ROOM_COUNT = 5;

struct Door {
    Rectangle rect;
    bool open;
};

struct Switch {
    Rectangle rect;
    int doorIndex;
    bool pressed;
};

struct Level {
    const char* name = "";
    const char* hint = "";
    std::vector<Rectangle> platforms;
    std::vector<Rectangle> spikes;
    std::vector<Switch> switches;
    std::vector<Door> doors;
    std::vector<Enemy> enemies;
    Vector2 playerStart = {};
    Rectangle exit = {};
};

Level BuildRoom(int room);

void DrawLevel(const Level& level);
