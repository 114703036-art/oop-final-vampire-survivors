#include "Enemy.h"
#include <cmath>
#include <algorithm>

void Enemy::update(float dt) {
    if (damageCooldown > 0.f) damageCooldown -= dt;
}

void Enemy::moveToward(Vector2 target, float dt) {
    float cx = position.x + size.x / 2.f;
    float cy = position.y + size.y / 2.f;
    float dx = target.x - cx;
    float dy = target.y - cy;
    float dist = std::sqrt(dx * dx + dy * dy);
    if (dist < 1.f) return;
    position.x += (dx / dist) * speed * dt;
    position.y += (dy / dist) * speed * dt;
}

void Enemy::takeDamage(int dmg) {
    hp = std::max(0, hp - dmg);
    if (hp == 0) setActive(false);
}
