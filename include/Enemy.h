#pragma once
#include "GameObject.h"

class Enemy : public GameObject {
public:
    Enemy(float x, float y, float speed = 80.f, int hp = 30)
        : GameObject(x, y, 32.f, 32.f, RED, "enemy"),
          speed(speed), hp(hp), maxHp(hp),
          damageCooldown(0.f), damageCooldownMax(0.8f) {}

    void update(float dt) override;
    void moveToward(Vector2 target, float dt);

    int  getHp()    const { return hp; }
    int  getMaxHp() const { return maxHp; }
    bool isAlive()  const { return hp > 0; }
    int  getDamage() const { return 10; }

    void takeDamage(int dmg);
    bool canDamagePlayer()  const { return damageCooldown <= 0.f; }
    void resetDamageCooldown()    { damageCooldown = damageCooldownMax; }

private:
    float speed;
    int   hp, maxHp;
    float damageCooldown;
    float damageCooldownMax;
};
