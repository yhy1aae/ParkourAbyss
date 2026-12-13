// level.cpp - builds the rooms, platforms, switches and doors.

#include "level.h"
#include "player.h"   // PLAYER_HEIGHT, to stand the player on the floor

const float FLOOR_Y = 680.0f;   // top of the floor
const float WALL = 40.0f;       // thickness of the floor and the side walls

// Every room has a floor, a ceiling and a wall on each side.
// (Without the ceiling, the player could wall-jump up a side wall and out of the room.)
static void AddFloorAndWalls(Level& level) {
    level.platforms.push_back({ 0, FLOOR_Y, SCREEN_WIDTH, WALL });               // floor
    level.platforms.push_back({ 0, 0, SCREEN_WIDTH, WALL });                     // ceiling
    level.platforms.push_back({ 0, 0, WALL, SCREEN_HEIGHT });                    // left wall
    level.platforms.push_back({ SCREEN_WIDTH - WALL, 0, WALL, SCREEN_HEIGHT });  // right wall
}

Level BuildRoom(int room) {
    Level level;
    AddFloorAndWalls(level);
    level.playerStart = { 80, FLOOR_Y - PLAYER_HEIGHT };
    level.exit = { SCREEN_WIDTH - WALL - 60, FLOOR_Y - 90, 50, 90 };

    switch (room) {
    case 0:
        // TEST LAYOUT - replace it with the real room 1.
        level.platforms.push_back({ 260, 560, 200, 20 });
        level.platforms.push_back({ 540, 440, 200, 20 });
        level.platforms.push_back({ 820, 320, 160, 20 });

        level.spikes.push_back({ 480, FLOOR_Y - 20, 140, 20 });

        level.enemies.push_back(MakeEnemy(700, FLOOR_Y - ENEMY_SIZE, 640, 900));

        // The switch on the high ledge opens door 0, which blocks the exit.
        level.doors.push_back({ { 1080, FLOOR_Y - 140, 30, 140 }, false });
        level.switches.push_back({ { 880, 300, 40, 20 }, 0, false });
        break;

    default:
        // TODO: rooms 2 to 5. Until they are built they are empty rooms.
        break;
    }

    return level;
}

void DrawLevel(const Level& level) {
    const Color rock = { 70, 62, 80, 255 };
    const Color rockEdge = { 110, 100, 125, 255 };

    for (const Rectangle& platform : level.platforms) {
        DrawRectangleRec(platform, rock);
        DrawRectangleLinesEx(platform, 2, rockEdge);
    }

    // Spikes: a row of triangles along the rectangle.
    const float tooth = 20.0f;
    for (const Rectangle& spikes : level.spikes) {
        for (float x = spikes.x; x + tooth <= spikes.x + spikes.width; x += tooth) {
            DrawTriangle({ x + tooth / 2, spikes.y },
                         { x, spikes.y + spikes.height },
                         { x + tooth, spikes.y + spikes.height }, LIGHTGRAY);
        }
    }

    for (const Door& door : level.doors) {
        if (!door.open) {
            DrawRectangleRec(door.rect, BROWN);
        }
    }

    for (const Switch& sw : level.switches) {
        DrawRectangleRec(sw.rect, sw.pressed ? GREEN : ORANGE);
    }

    DrawRectangleRec(level.exit, Color{ 40, 150, 100, 255 });
    DrawText("EXIT", (int)level.exit.x + 2, (int)level.exit.y - 24, 20, RAYWHITE);
}
