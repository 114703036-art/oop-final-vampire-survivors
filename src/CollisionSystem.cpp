#include "CollisionSystem.h"

CollisionResult CollisionSystem::resolve(
    Player& player,
    std::vector<std::unique_ptr<Enemy>>& enemies,
    std::vector<std::unique_ptr<Projectile>>& projectiles)
{
    CollisionResult result;

    // Projectile vs Enemy
    for (auto& proj : projectiles) {
        if (!proj->isActive()) continue;
        for (auto& enemy : enemies) {
            if (!enemy->isActive()) continue;
            if (CheckCollisionRecs(proj->getRect(), enemy->getRect())) {
                enemy->takeDamage(proj->getDamage());
                proj->setActive(false);
                if (!enemy->isAlive()) result.kills++;
                break;
            }
        }
    }

    // Enemy vs Player
    for (auto& enemy : enemies) {
        if (!enemy->isActive()) continue;
        if (CheckCollisionRecs(enemy->getRect(), player.getRect())) {
            if (enemy->canDamagePlayer()) {
                player.takeDamage(enemy->getDamage());
                enemy->resetDamageCooldown();
            }
        }
    }

    return result;
}
