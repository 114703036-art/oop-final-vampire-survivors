#pragma once
#include <memory>
#include <string>
#include "Player.h"
#include "Enemy.h"
#include "Projectile.h"

class GameObjectFactory {
public:
    static std::unique_ptr<Player>     createPlayer(float x, float y);
    static std::unique_ptr<Enemy>      createEnemy(float x, float y, int wave = 1);
    static std::unique_ptr<Projectile> createProjectile(float x, float y,
                                                         Vector2 direction);
};
