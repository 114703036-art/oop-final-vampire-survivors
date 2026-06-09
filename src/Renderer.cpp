#include "Renderer.h"
#include <cmath>

// ── Public entry point ────────────────────────────────────────────────────────
void Renderer::drawWorld(const GameWorld& world) {
    BeginDrawing();
    ClearBackground({18, 18, 28, 255});

    // Draw projectiles
    for (const auto& p : world.getProjectiles())
        if (p->isActive()) drawProjectile(*p);

    // Draw enemies
    for (const auto& e : world.getEnemies())
        if (e->isActive()) drawEnemy(*e);

    // Draw player
    if (world.getPlayer().isActive())
        drawPlayer(world.getPlayer());

    // HUD
    drawHUD(world, GetScreenWidth());

    // Game over overlay
    if (world.isGameOver())
        drawGameOver(GetScreenWidth(), GetScreenHeight(),
                     world.getSurvivalTime(), world.getKillCount());

    EndDrawing();
}

// ── Object drawing ────────────────────────────────────────────────────────────
void Renderer::drawPlayer(const Player& p) {
    Rectangle r = p.getRect();

    // Body
    DrawRectangleRec(r, SKYBLUE);
    DrawRectangleLinesEx(r, 2.f, WHITE);

    // Little "P" label
    DrawText("P",
             (int)(r.x + r.width / 2 - 5),
             (int)(r.y + r.height / 2 - 8), 16, WHITE);

    drawHealthBar(p.getPosition(), p.getSize(),
                  p.getHp(), p.getMaxHp(), GREEN);
}

void Renderer::drawEnemy(const Enemy& e) {
    Rectangle r = e.getRect();

    DrawRectangleRec(r, RED);
    DrawRectangleLinesEx(r, 1.5f, MAROON);
    DrawText("E",
             (int)(r.x + r.width / 2 - 5),
             (int)(r.y + r.height / 2 - 8), 14, WHITE);

    drawHealthBar(e.getPosition(), e.getSize(),
                  e.getHp(), e.getMaxHp(), ORANGE);
}

void Renderer::drawProjectile(const Projectile& proj) {
    Rectangle r = proj.getRect();
    DrawCircle((int)(r.x + r.width / 2),
               (int)(r.y + r.height / 2),
               r.width / 2.f, YELLOW);
}

// ── Health bar ────────────────────────────────────────────────────────────────
void Renderer::drawHealthBar(Vector2 pos, Vector2 sz, int hp, int maxHp, Color col) {
    const float barW  = sz.x;
    const float barH  = 4.f;
    const float barY  = pos.y - 8.f;

    DrawRectangle((int)pos.x, (int)barY, (int)barW, (int)barH, DARKGRAY);

    float ratio = (maxHp > 0) ? (float)hp / (float)maxHp : 0.f;
    DrawRectangle((int)pos.x, (int)barY,
                  (int)(barW * ratio), (int)barH, col);
}

// ── HUD overlay ───────────────────────────────────────────────────────────────
void Renderer::drawHUD(const GameWorld& world, int screenW) {
    const Player& p = world.getPlayer();

    // HP bar (large, top-left)
    int barW = 200, barH = 14;
    float ratio = (p.getMaxHp() > 0) ? (float)p.getHp() / p.getMaxHp() : 0.f;
    DrawRectangle(10, 10, barW, barH, DARKGRAY);
    DrawRectangle(10, 10, (int)(barW * ratio), barH,
                  ratio > 0.5f ? GREEN : (ratio > 0.25f ? ORANGE : RED));
    DrawRectangleLinesEx({10, 10, (float)barW, (float)barH}, 1.f, LIGHTGRAY);
    DrawText(TextFormat("HP  %d / %d", p.getHp(), p.getMaxHp()),
             16, 12, 12, WHITE);

    // Survival time
    int mins = (int)world.getSurvivalTime() / 60;
    int secs = (int)world.getSurvivalTime() % 60;
    DrawText(TextFormat("Time  %02d:%02d", mins, secs), 10, 30, 16, LIGHTGRAY);

    // Kill count
    DrawText(TextFormat("Kills  %d", world.getKillCount()), 10, 50, 16, LIGHTGRAY);

    // FPS (top-right)
    DrawText(TextFormat("FPS %d", GetFPS()), screenW - 70, 10, 14, LIME);

    // Control hint (bottom)
    DrawText("WASD / Arrows to move  |  Auto-attack enabled",
             10, GetScreenHeight() - 22, 13, {150, 150, 150, 200});
}

// ── Game Over screen ──────────────────────────────────────────────────────────
void Renderer::drawGameOver(int screenW, int screenH,
                            float survivalTime, int kills) {
    // Dark overlay
    DrawRectangle(0, 0, screenW, screenH, {0, 0, 0, 160});

    const char* goText = "GAME OVER";
    int goSize   = 60;
    int goWidth  = MeasureText(goText, goSize);
    DrawText(goText,
             screenW / 2 - goWidth / 2,
             screenH / 2 - 80, goSize, RED);

    int mins = (int)survivalTime / 60;
    int secs = (int)survivalTime % 60;

    const char* timeText = TextFormat("Survived  %02d:%02d", mins, secs);
    DrawText(timeText,
             screenW / 2 - MeasureText(timeText, 24) / 2,
             screenH / 2 + 0, 24, WHITE);

    const char* killText = TextFormat("Enemies killed:  %d", kills);
    DrawText(killText,
             screenW / 2 - MeasureText(killText, 24) / 2,
             screenH / 2 + 34, 24, WHITE);

    const char* hint = "Close the window to exit";
    DrawText(hint,
             screenW / 2 - MeasureText(hint, 16) / 2,
             screenH / 2 + 80, 16, LIGHTGRAY);
}
