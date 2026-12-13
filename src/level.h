#pragma once
// level.h - the rooms: platforms, spikes, switches, doors, enemies and the exit.

#include <vector>
#include "raylib.h"
#include "enemy.h"

// Each room fills exactly one screen.
const int SCREEN_WIDTH = 1280;
const int SCREEN_HEIGHT = 720;
const int ROOM_COUNT = 5;

struct Door {
    Rectangle rect;
    bool open;        // a closed door is solid, like a platform
};

struct Switch {
    Rectangle rect;
    int doorIndex;    // the door in Level::doors that this switch opens
    bool pressed;
};

struct Level {
    const char* name = "";             // shown when you enter the room
    const char* hint = "";             // a short tip shown at the top of the room
    std::vector<Rectangle> platforms;  // solid: floor, ceiling, walls and ledges
    std::vector<Rectangle> spikes;     // touching one costs a life
    std::vector<Switch> switches;
    std::vector<Door> doors;
    std::vector<Enemy> enemies;
    Vector2 playerStart = {};          // where the player appears (top-left corner)
    Rectangle exit = {};               // the way out: touch it to go to the next room
};

// Builds room number `room` (0 = first room, ROOM_COUNT - 1 = last room).
Level BuildRoom(int room);

void DrawLevel(const Level& level);
