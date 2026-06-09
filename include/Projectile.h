#pragma once
#include "GameObject.h"

class Projectile : public GameObject {
public:
    Projectile(float x, float y, Vector2 direction, float speed = 400.f, int damage = 20)
        : GameObject(x, y, 10.f, 10.f, YELLOW, "projectile"),
          direction(direction), speed(speed), damage(damage) {}

    void update(float dt) override;

    int     getDamage()   const { return damage; }

    // Deactivate if outside screen bounds
    void checkBounds(int screenW, int screenH);

private:
    Vector2 direction;   // normalized
    float   speed;
    int     damage;
};
