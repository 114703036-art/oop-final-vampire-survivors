#include "AutoAttack.h"
#include "GameObjectFactory.h"
#include <cmath>
#include <limits>

std::vector<std::unique_ptr<Projectile>> AutoAttack::tryAttack(
    Player& player,
    const std::vector<std::unique_ptr<Enemy>>& enemies)
{
    std::vector<std::unique_ptr<Projectile>> shots;
    if (!player.canAttack()) return shots;

    const Enemy* target = findNearest(player.getPosition(), enemies);
    if (!target) return shots;

    // Direction from player center to enemy center
    Vector2 pCenter = { player.getPosition().x + player.getSize().x / 2.f,
                        player.getPosition().y + player.getSize().y / 2.f };
    Vector2 eCenter = { target->getPosition().x + target->getSize().x / 2.f,
                        target->getPosition().y + target->getSize().y / 2.f };

    float dx = eCenter.x - pCenter.x;
    float dy = eCenter.y - pCenter.y;
    float dist = std::sqrt(dx * dx + dy * dy);
    if (dist < 1.f) return shots;

    Vector2 dir = { dx / dist, dy / dist };
    shots.push_back(GameObjectFactory::createProjectile(pCenter.x - 5.f,
                                                        pCenter.y - 5.f, dir));
    player.resetAttackCooldown();
    return shots;
}

const Enemy* AutoAttack::findNearest(
    Vector2 origin,
    const std::vector<std::unique_ptr<Enemy>>& enemies) const
{
    const Enemy* nearest = nullptr;
    float minDist = std::numeric_limits<float>::max();

    for (const auto& e : enemies) {
        if (!e->isActive()) continue;
        float dx = e->getPosition().x - origin.x;
        float dy = e->getPosition().y - origin.y;
        float d  = dx * dx + dy * dy;
        if (d < minDist) { minDist = d; nearest = e.get(); }
    }
    return nearest;
}
