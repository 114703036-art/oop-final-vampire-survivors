#include "Projectile.h"

void Projectile::update(float dt) {
    position.x += direction.x * speed * dt;
    position.y += direction.y * speed * dt;
}

void Projectile::checkBounds(int screenW, int screenH) {
    if (position.x < -20 || position.x > screenW + 20 ||
        position.y < -20 || position.y > screenH + 20) {
        setActive(false);
    }
}
