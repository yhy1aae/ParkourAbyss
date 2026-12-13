// game.cpp - runs the game: screens, lives, timer, switches, the exit and the best time.

#include "game.h"
#include <fstream>

const char* const BEST_TIME_FILE = "besttime.txt";
const float BANNER_TIME = 2.5f;      // how long a room's name shows (seconds)
const float HIT_FLASH_TIME = 0.4f;   // how long the red flash lasts after losing a life

// ---- Best time (besttime.txt holds one number: the best time in seconds) ----

float LoadBestTime() {
    std::ifstream file(BEST_TIME_FILE);
    float seconds = 0.0f;
    if (file >> seconds && seconds > 0.0f) {
        return seconds;
    }
    return 0.0f;                     // no file yet, or nothing valid in it
}

void SaveBestTime(float seconds) {
    std::ofstream file(BEST_TIME_FILE);
    file << seconds << "\n";
}

// ---- Starting things ----

void InitGame(Game& game) {
    game = Game{};
    game.bestTime = LoadBestTime();
    game.state = GameState::Title;
    LoadRoom(game, 0);               // room 1 is drawn behind the title screen
    game.bannerTimer = 0.0f;
}

void StartRun(Game& game) {
    game.lives = START_LIVES;
    game.timer = 0.0f;
    game.newBest = false;
    game.hitFlash = 0.0f;
    game.state = GameState::Playing;
    LoadRoom(game, 0);
}

void LoadRoom(Game& game, int room) {
    game.room = room;
    game.level = BuildRoom(room);    // a fresh room: doors closed, enemies back at their start
    InitPlayer(game.player, game.level.playerStart);
    game.bannerTimer = BANNER_TIME;
}

// ---- What happens while playing ----

// Touching spikes or an enemy, or falling out of the room?
static bool TouchesHazard(const Game& game) {
    const Rectangle& body = game.player.body;

    // The hit boxes are a little smaller than what is drawn, so a near miss looks like one.
    for (const Rectangle& s : game.level.spikes) {
        Rectangle hit = { s.x + 2, s.y + 6, s.width - 4, s.height - 6 };
        if (CheckCollisionRecs(body, hit)) return true;
    }
    for (const Enemy& e : game.level.enemies) {
        Rectangle hit = { e.body.x + 3, e.body.y + 3, e.body.width - 6, e.body.height - 6 };
        if (CheckCollisionRecs(body, hit)) return true;
    }
    return body.y > SCREEN_HEIGHT;
}

static void LoseLife(Game& game) {
    game.lives--;
    game.hitFlash = HIT_FLASH_TIME;
    if (game.lives <= 0) {
        game.state = GameState::GameOver;
        return;
    }
    LoadRoom(game, game.room);       // back to the start of this room, the clock keeps running
    game.bannerTimer = 0.0f;
}

static void WinRun(Game& game) {
    game.state = GameState::Won;
    game.newBest = (game.bestTime <= 0.0f || game.timer < game.bestTime);
    if (game.newBest) {
        game.bestTime = game.timer;
        SaveBestTime(game.timer);
    }
}

void UpdateGame(Game& game, float dt) {
    if (game.hitFlash > 0) {
        game.hitFlash -= dt;
    }

    switch (game.state) {
    case GameState::Title:
    case GameState::GameOver:
    case GameState::Won:
        if (IsKeyPressed(KEY_ENTER)) {
            StartRun(game);
        }
        return;
    case GameState::Paused:
        if (IsKeyPressed(KEY_P)) {
            game.state = GameState::Playing;
        }
        return;
    case GameState::Playing:
        break;
    }

    if (IsKeyPressed(KEY_P)) {
        game.state = GameState::Paused;
        return;
    }

    game.timer += dt;
    if (game.bannerTimer > 0) {
        game.bannerTimer -= dt;
    }

    UpdatePlayer(game.player, game.level, dt);
    for (Enemy& enemy : game.level.enemies) {
        UpdateEnemy(enemy, dt);
    }

    const Rectangle& body = game.player.body;

    // Touching a switch presses it and opens its door.
    for (Switch& sw : game.level.switches) {
        if (!sw.pressed && CheckCollisionRecs(body, sw.rect)) {
            sw.pressed = true;
            if (sw.doorIndex >= 0 && sw.doorIndex < (int)game.level.doors.size()) {
                game.level.doors[sw.doorIndex].open = true;
            }
        }
    }

    if (TouchesHazard(game)) {
        LoseLife(game);
        return;
    }

    // The exit leads to the next room, or out of the cave after the last one.
    if (CheckCollisionRecs(body, game.level.exit)) {
        if (game.room + 1 < ROOM_COUNT) {
            LoadRoom(game, game.room + 1);
        } else {
            WinRun(game);
        }
    }
}

// ---- Drawing ----

// A time as minutes:seconds.hundredths, e.g. 1:05.32
static const char* FormatTime(float seconds) {
    int minutes = (int)seconds / 60;
    return TextFormat("%d:%05.2f", minutes, seconds - minutes * 60);
}

// Draws text centred horizontally on the screen.
static void DrawCentered(const char* text, int y, int size, Color color) {
    int width = MeasureText(text, size);
    DrawText(text, (SCREEN_WIDTH - width) / 2, y, size, color);
}

// Darkens everything drawn so far, so text on top is easy to read.
static void DrawShade(unsigned char alpha) {
    DrawRectangle(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, Color{ 0, 0, 0, alpha });
}

static void DrawHud(const Game& game) {
    // The HUD sits on the ceiling.
    DrawText(TextFormat("Room %d/%d", game.room + 1, ROOM_COUNT), 60, 11, 20, RAYWHITE);
    DrawText("Lives:", 200, 11, 20, RAYWHITE);
    for (int i = 0; i < START_LIVES; i++) {
        Color c = (i < game.lives) ? SKYBLUE : Color{ 60, 60, 70, 255 };
        DrawRectangle(270 + i * 22, 12, 14, 18, c);
    }
    DrawText(TextFormat("Time %s", FormatTime(game.timer)), 360, 11, 20, RAYWHITE);
    if (game.bestTime > 0) {
        DrawText(TextFormat("Best %s", FormatTime(game.bestTime)), 540, 11, 20, GOLD);
    }
    DrawText("P = pause", SCREEN_WIDTH - 150, 11, 20, Color{ 200, 200, 210, 255 });
}

static void DrawRoomBanner(const Game& game) {
    if (game.bannerTimer <= 0 || game.state != GameState::Playing) {
        return;
    }
    float fade = game.bannerTimer < 0.5f ? game.bannerTimer / 0.5f : 1.0f;
    unsigned char alpha = (unsigned char)(255 * fade);
    DrawRectangle(0, 150, SCREEN_WIDTH, 70, Color{ 0, 0, 0, (unsigned char)(150 * fade) });
    DrawCentered(game.level.name, 165, 40, Color{ 255, 235, 170, alpha });
}

static void DrawTitle(const Game& game) {
    DrawShade(190);
    DrawCentered("PARKOUR ABYSS", 120, 80, Color{ 255, 235, 170, 255 });
    DrawCentered("You are trapped deep in a dark cave. Get out through 5 rooms,", 230, 24, RAYWHITE);
    DrawCentered("with only 3 lives, as fast as you can.", 262, 24, RAYWHITE);

    DrawCentered("Move: arrow keys or A/D (Q/D on AZERTY)   Jump: SPACE (twice to double jump)", 340, 20, LIGHTGRAY);
    DrawCentered("Dash: SHIFT   Wall-jump: jump while touching a wall   Pause: P", 370, 20, LIGHTGRAY);
    DrawCentered("Avoid spikes and enemies. Touch switches to open doors.", 400, 20, LIGHTGRAY);

    if (game.bestTime > 0) {
        DrawCentered(TextFormat("Best time: %s", FormatTime(game.bestTime)), 470, 28, GOLD);
    }
    if (((int)(GetTime() * 2)) % 2 == 0) {
        DrawCentered("Press ENTER to start", 540, 32, RAYWHITE);
    }
}

void DrawGame(const Game& game) {
    ClearBackground(Color{ 16, 14, 22, 255 });   // dark cave

    DrawLevel(game.level);
    if (game.state != GameState::Title) {
        // The room's tip, just under the ceiling (drawn behind the player).
        DrawCentered(game.level.hint, 52, 20, Color{ 170, 165, 190, 255 });
    }
    for (const Enemy& enemy : game.level.enemies) {
        DrawEnemy(enemy);
    }

    if (game.state == GameState::Title) {
        DrawTitle(game);
        return;
    }

    DrawPlayer(game.player);
    DrawHud(game);
    DrawRoomBanner(game);

    if (game.hitFlash > 0) {
        DrawRectangle(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT,
                      Color{ 220, 30, 30, (unsigned char)(140 * game.hitFlash / HIT_FLASH_TIME) });
    }

    switch (game.state) {
    case GameState::Paused:
        DrawShade(150);
        DrawCentered("PAUSED", 270, 60, RAYWHITE);
        DrawCentered("Press P to keep going, ESC to quit", 350, 24, LIGHTGRAY);
        break;
    case GameState::GameOver:
        DrawShade(170);
        DrawCentered("GAME OVER", 250, 70, RED);
        DrawCentered(TextFormat("You reached room %d of %d", game.room + 1, ROOM_COUNT), 340, 26, RAYWHITE);
        DrawCentered("Press ENTER to try again", 400, 26, RAYWHITE);
        break;
    case GameState::Won:
        DrawShade(170);
        DrawCentered("YOU ESCAPED!", 210, 70, Color{ 255, 235, 170, 255 });
        DrawCentered(TextFormat("Time: %s", FormatTime(game.timer)), 310, 36, RAYWHITE);
        if (game.newBest) {
            DrawCentered("New best time!", 360, 30, GOLD);
        } else {
            DrawCentered(TextFormat("Best: %s", FormatTime(game.bestTime)), 360, 30, GOLD);
        }
        DrawCentered("Press ENTER to play again", 440, 26, RAYWHITE);
        break;
    default:
        break;
    }
}
