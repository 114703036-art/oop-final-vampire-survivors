#pragma once
#include "GameWorld.h"

// UI layer — reads from GameWorld, never writes back
class Renderer {
public:
    static void drawWorld(const GameWorld& world);

private:
    static void drawPlayer(const Player& p);
    static void drawEnemy(const Enemy& e);
    static void drawProjectile(const Projectile& proj);
    static void drawHUD(const GameWorld& world, int screenW);
    static void drawGameOver(int screenW, int screenH,
                             float survivalTime, int kills);

    // Draw a health bar above a game object
    static void drawHealthBar(Vector2 pos, Vector2 size, int hp, int maxHp, Color col);
};
