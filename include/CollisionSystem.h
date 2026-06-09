#pragma once
#include <vector>
#include <memory>
#include "Player.h"
#include "Enemy.h"
#include "Projectile.h"

struct CollisionResult {
    int kills = 0;
};

// Pure logic — no rendering, no raylib draw calls
class CollisionSystem {
public:
    // Projectile vs Enemy: damages enemies, deactivates projectiles on hit
    // Enemy vs Player:    damages player (with cooldown per enemy)
    CollisionResult resolve(
        Player& player,
        std::vector<std::unique_ptr<Enemy>>& enemies,
        std::vector<std::unique_ptr<Projectile>>& projectiles);
};
