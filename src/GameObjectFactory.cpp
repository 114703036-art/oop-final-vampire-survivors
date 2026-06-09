#include "GameObjectFactory.h"
#include <algorithm>

std::unique_ptr<Player> GameObjectFactory::createPlayer(float x, float y) {
    return std::make_unique<Player>(x, y, 200.f, 100);
}

std::unique_ptr<Enemy> GameObjectFactory::createEnemy(float x, float y, int wave) {
    // Enemies get faster and tougher each wave tier
    float speed = 70.f + wave * 12.f;
    int   hp    = 20  + wave * 10;
    return std::make_unique<Enemy>(x, y, speed, hp);
}

std::unique_ptr<Projectile> GameObjectFactory::createProjectile(
    float x, float y, Vector2 direction)
{
    return std::make_unique<Projectile>(x, y, direction, 420.f, 25);
}
