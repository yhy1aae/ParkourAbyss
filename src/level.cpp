#include "level.h"
#include "player.h"

const float FLOOR_Y = 680.0f;
const float WALL = 40.0f;

static void AddFloorAndWalls(Level& level) {
    level.platforms.push_back({ 0, FLOOR_Y, SCREEN_WIDTH, WALL });
    level.platforms.push_back({ 0, 0, SCREEN_WIDTH, WALL });
    level.platforms.push_back({ 0, 0, WALL, SCREEN_HEIGHT });
    level.platforms.push_back({ SCREEN_WIDTH - WALL, 0, WALL, SCREEN_HEIGHT });
}

static Rectangle FloorSpikes(float x, float width) {
    return { x, FLOOR_Y - 20, width, 20 };
}

Level BuildRoom(int room) {
    Level level;
    AddFloorAndWalls(level);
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
        level.doors.push_back({ { 1080, WALL, 30, FLOOR_Y - WALL }, false });
        level.switches.push_back({ { 880, 300, 40, 20 }, 0, false });
        break;

    case 1:
        level.name = "Room 2 - Double Jump";
        level.hint = "Too high? Press SPACE again in the air to double jump.";
        level.platforms.push_back({ 260, 460, 160, 20 });
        level.platforms.push_back({ 560, 300, 140, 20 });
        level.platforms.push_back({ 840, 420, 140, 20 });
        level.spikes.push_back(FloorSpikes(440, 560));
        level.enemies.push_back(MakeEnemy(300, FLOOR_Y - ENEMY_SIZE, 240, 440));
        break;

    case 2:
        level.name = "Room 3 - The Gap";
        level.hint = "Too far? Dash with SHIFT - in the air too.";
        level.platforms.push_back({ 200, 560, 220, 20 });
        level.platforms.push_back({ 880, 560, 180, 20 });
        level.spikes.push_back(FloorSpikes(200, 860));
        level.enemies.push_back(MakeBat(600, 450, 470, 830));
        break;

    case 3:
        level.name = "Room 4 - The Pillar";
        level.hint = "Jump at the pillar, then jump again from it. Keep wall-jumping to climb.";
        level.platforms.push_back({ 600, 160, 40, 520 });
        level.platforms.push_back({ 800, 440, 160, 20 });
        level.spikes.push_back(FloorSpikes(640, 420));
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
        level.doors.push_back({ { 1100, WALL, 30, FLOOR_Y - WALL }, false });
        level.switches.push_back({ { 890, 280, 40, 20 }, 0, false });
        break;

    default:
        break;
    }

    return level;
}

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
    const Color standOn = { 90, 210, 170, 255 };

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

    for (const Switch& sw : level.switches) {
        if (sw.pressed) {
            DrawRectangle((int)sw.rect.x, (int)(sw.rect.y + sw.rect.height - 6), (int)sw.rect.width, 6, GREEN);
        } else {
            DrawRectangleRec(sw.rect, ORANGE);
        }
    }

    const Rectangle& e = level.exit;
    DrawRectangleRec({ e.x - 6, e.y - 6, e.width + 12, e.height + 6 }, Color{ 255, 220, 120, 60 });
    DrawRectangleRec(e, Color{ 255, 235, 170, 255 });
    DrawText("EXIT", (int)e.x + 2, (int)e.y - 26, 20, Color{ 255, 235, 170, 255 });
}
