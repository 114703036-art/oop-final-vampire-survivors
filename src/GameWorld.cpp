#include "GameWorld.h"
#include "GameObjectFactory.h"
#include <algorithm>

GameWorld::GameWorld(int screenW, int screenH)
    : screenW(screenW), screenH(screenH),
      spawner(screenW, screenH, 2.f)
{
    player = GameObjectFactory::createPlayer(screenW / 2.f - 18.f,
                                             screenH / 2.f - 18.f);
}

void GameWorld::update(float dt) {
    if (gameOver) return;

    survivalTime += dt;

    // Update player
    player->update(dt);
    player->clamp(screenW, screenH);

    // Spawn new enemies
    spawner.update(dt);
    auto newEnemies = spawner.flush();
    for (auto& e : newEnemies)
        enemies.push_back(std::move(e));

    // Update enemies — move toward player center
    Vector2 playerCenter = {
        player->getPosition().x + player->getSize().x / 2.f,
        player->getPosition().y + player->getSize().y / 2.f
    };
    for (auto& e : enemies) {
        if (e->isActive()) {
            e->update(dt);
            e->moveToward(playerCenter, dt);
        }
    }

    // Auto attack
    auto shots = autoAttack.tryAttack(*player, enemies);
    for (auto& s : shots)
        projectiles.push_back(std::move(s));

    // Update projectiles
    for (auto& p : projectiles) {
        if (p->isActive()) {
            p->update(dt);
            p->checkBounds(screenW, screenH);
        }
    }

    // Collision
    CollisionResult cr = collisionSystem.resolve(*player, enemies, projectiles);
    killCount += cr.kills;

    // Remove dead objects
    removeDeadObjects();

    // Game over check
    if (!player->isAlive()) gameOver = true;
}

void GameWorld::removeDeadObjects() {
    enemies.erase(
        std::remove_if(enemies.begin(), enemies.end(),
                       [](const auto& e) { return !e->isActive(); }),
        enemies.end());

    projectiles.erase(
        std::remove_if(projectiles.begin(), projectiles.end(),
                       [](const auto& p) { return !p->isActive(); }),
        projectiles.end());
}
