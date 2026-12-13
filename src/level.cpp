// level.cpp - builds the rooms, platforms, switches and doors.
//
// Each room teaches one move and then asks for it, and the rooms get harder:
//   1 The Way Out   jumping, a switch that opens a door
//   2 Double Jump   ledges too high for one jump
//   3 The Gap       a spike pit too wide to jump: dash across
//   4 The Pillar    a pillar too tall to jump: wall-jump up it
//   5 Daylight      everything together
//
// Useful numbers for designing rooms (from player.cpp):
//   one jump rises about 130 px, a double jump about 259 px,
//   a running jump covers about 210 px, a dash about 150 px,
//   and wall-jumping climbs any tall wall.

#include "level.h"
#include "player.h"   // PLAYER_HEIGHT, to stand the player on the floor

const float FLOOR_Y = 680.0f;   // top of the floor
const float WALL = 40.0f;       // thickness of the floor, ceiling and side walls

// Every room has a floor, a ceiling and a wall on each side.
// (Without the ceiling, the player could wall-jump up a side wall and out of the room.)
static void AddFloorAndWalls(Level& level) {
    level.platforms.push_back({ 0, FLOOR_Y, SCREEN_WIDTH, WALL });               // floor
    level.platforms.push_back({ 0, 0, SCREEN_WIDTH, WALL });                     // ceiling
    level.platforms.push_back({ 0, 0, WALL, SCREEN_HEIGHT });                    // left wall
    level.platforms.push_back({ SCREEN_WIDTH - WALL, 0, WALL, SCREEN_HEIGHT });  // right wall
}

// Spikes lying on the floor from x to x + width.
static Rectangle FloorSpikes(float x, float width) {
    return { x, FLOOR_Y - 20, width, 20 };
}

Level BuildRoom(int room) {
    Level level;
    AddFloorAndWalls(level);
    // Every room starts at the bottom left, in a safe spot, and ends at the bottom right.
    level.playerStart = { 80, FLOOR_Y - PLAYER_HEIGHT };
    level.exit = { SCREEN_WIDTH - WALL - 60, FLOOR_Y - 90, 50, 90 };

    switch (room) {
    case 0:
        level.name = "Room 1 - The Way Out";
        level.hint = "Jump up the ledges with SPACE. Touch the orange switch to open the door.";
        level.platforms.push_back({ 260, 560, 200, 20 });
        level.platforms.push_back({ 540, 440, 200, 20 });
        level.platforms.push_back({ 820, 320, 160, 20 });
        level.spikes.push_back(FloorSpikes(480, 140));
        level.enemies.push_back(MakeEnemy(700, FLOOR_Y - ENEMY_SIZE, 640, 900));
        // The switch on the high ledge opens door 0, which blocks the exit.
        // Doors reach the ceiling, so you can't jump over them.
        level.doors.push_back({ { 1080, WALL, 30, FLOOR_Y - WALL }, false });
        level.switches.push_back({ { 880, 300, 40, 20 }, 0, false });
        break;

    case 1:
        level.name = "Room 2 - Double Jump";
        level.hint = "Too high? Press SPACE again in the air to double jump.";
        // Floating ledges, no walls: the only way up is the double jump.
        level.platforms.push_back({ 260, 460, 160, 20 });    // 220 above the floor: too high for one jump
        level.platforms.push_back({ 560, 300, 140, 20 });    // 160 higher again
        level.platforms.push_back({ 840, 420, 140, 20 });    // then down, and over the spikes
        level.spikes.push_back(FloorSpikes(440, 560));
        level.enemies.push_back(MakeEnemy(300, FLOOR_Y - ENEMY_SIZE, 240, 440));  // under the first ledge
        break;

    case 2:
        level.name = "Room 3 - The Gap";
        level.hint = "Too far? Dash with SHIFT - in the air too.";
        level.platforms.push_back({ 200, 560, 220, 20 });    // take-off ledge
        level.platforms.push_back({ 880, 560, 180, 20 });    // landing ledge, 460 px away
        level.spikes.push_back(FloorSpikes(200, 860));       // spikes under the whole gap
        level.enemies.push_back(MakeBat(600, 450, 470, 830));
        break;

    case 3:
        level.name = "Room 4 - The Pillar";
        level.hint = "Jump at the pillar, then jump again from it. Keep wall-jumping to climb.";
        level.platforms.push_back({ 600, 160, 40, 520 });    // pillar: climb it, go over the top
        level.platforms.push_back({ 800, 440, 160, 20 });    // ledge on the other side
        level.spikes.push_back(FloorSpikes(640, 420));       // spikes behind the pillar
        level.enemies.push_back(MakeEnemy(300, FLOOR_Y - ENEMY_SIZE, 120, 480));
        break;

    case 4:
        level.name = "Room 5 - Daylight";
        level.hint = "Use everything you learned. Escape!";
        level.platforms.push_back({ 240, 540, 140, 20 });
        level.platforms.push_back({ 560, 440, 120, 20 });
        level.platforms.push_back({ 860, 300, 100, 20 });
        level.spikes.push_back(FloorSpikes(240, 760));
        level.enemies.push_back(MakeBat(450, 360, 390, 540));
        level.enemies.push_back(MakeEnemy(1030, FLOOR_Y - ENEMY_SIZE, 1000, 1095));
        // The switch on the highest ledge opens the last door.
        level.doors.push_back({ { 1100, WALL, 30, FLOOR_Y - WALL }, false });
        level.switches.push_back({ { 890, 280, 40, 20 }, 0, false });
        break;

    default:
        break;
    }

    return level;
}

// raylib only draws a triangle whose corners go round counter-clockwise on screen:
// top, bottom-left, bottom-right is that order.
static void DrawSpikes(const Rectangle& spikes, Color color) {
    const float tooth = 20.0f;
    for (float x = spikes.x; x + tooth <= spikes.x + spikes.width; x += tooth) {
        DrawTriangle({ x + tooth / 2, spikes.y },
                     { x, spikes.y + spikes.height },
                     { x + tooth, spikes.y + spikes.height }, color);
    }
}

void DrawLevel(const Level& level) {
    const Color rock = { 62, 56, 74, 255 };
    const Color rockEdge = { 95, 86, 110, 255 };
    const Color standOn = { 90, 210, 170, 255 };   // everything you can stand on has this bright top

    for (const Rectangle& platform : level.platforms) {
        DrawRectangleRec(platform, rock);
        DrawRectangleLinesEx(platform, 2, rockEdge);
        DrawRectangle((int)platform.x, (int)platform.y, (int)platform.width, 3, standOn);
    }

    for (const Rectangle& spikes : level.spikes) {
        DrawSpikes(spikes, Color{ 235, 90, 90, 255 });
    }

    for (const Door& door : level.doors) {
        if (!door.open) {
            DrawRectangleRec(door.rect, Color{ 140, 100, 60, 255 });
            DrawRectangleLinesEx(door.rect, 3, Color{ 90, 60, 35, 255 });
        }
    }

    // A switch is orange until pressed; then it is green and pushed down flat.
    for (const Switch& sw : level.switches) {
        if (sw.pressed) {
            DrawRectangle((int)sw.rect.x, (int)(sw.rect.y + sw.rect.height - 6), (int)sw.rect.width, 6, GREEN);
        } else {
            DrawRectangleRec(sw.rect, ORANGE);
        }
    }

    // The exit is daylight coming into the cave.
    const Rectangle& e = level.exit;
    DrawRectangleRec({ e.x - 6, e.y - 6, e.width + 12, e.height + 6 }, Color{ 255, 220, 120, 60 });
    DrawRectangleRec(e, Color{ 255, 235, 170, 255 });
    DrawText("EXIT", (int)e.x + 2, (int)e.y - 26, 20, Color{ 255, 235, 170, 255 });
}
