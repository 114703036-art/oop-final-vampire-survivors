#pragma once
#include <vector>
#include <memory>
#include "Player.h"
#include "Enemy.h"
#include "Projectile.h"
#include "Spawner.h"
#include "AutoAttack.h"
#include "CollisionSystem.h"

// Stores and manages all game objects
// Pure data/logic — no rendering
class GameWorld {
public:
    GameWorld(int screenW, int screenH);

    void update(float dt);

    // Accessors for Renderer
    const Player&                                    getPlayer()      const { return *player; }
    const std::vector<std::unique_ptr<Enemy>>&       getEnemies()     const { return enemies; }
    const std::vector<std::unique_ptr<Projectile>>&  getProjectiles() const { return projectiles; }

    bool  isGameOver()     const { return gameOver; }
    float getSurvivalTime() const { return survivalTime; }
    int   getKillCount()   const { return killCount; }

private:
    int screenW, screenH;

    std::unique_ptr<Player>                   player;
    std::vector<std::unique_ptr<Enemy>>       enemies;
    std::vector<std::unique_ptr<Projectile>>  projectiles;

    Spawner         spawner;
    AutoAttack      autoAttack;
    CollisionSystem collisionSystem;

    bool  gameOver    = false;
    float survivalTime = 0.f;
    int   killCount   = 0;

    void removeDeadObjects();
};
