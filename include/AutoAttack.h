#pragma once
#include <memory>
#include <vector>
#include "Projectile.h"
#include "Enemy.h"
#include "Player.h"

// Handles the player's automatic attack system
class AutoAttack {
public:
    AutoAttack() = default;

    // Returns new projectiles if player can attack; empty otherwise
    std::vector<std::unique_ptr<Projectile>> tryAttack(
        Player& player,
        const std::vector<std::unique_ptr<Enemy>>& enemies);

private:
    // Find the nearest active enemy; returns nullptr if none
    const Enemy* findNearest(
        Vector2 origin,
        const std::vector<std::unique_ptr<Enemy>>& enemies) const;
};
