#pragma once
#include "GameObject.h"

class Player : public GameObject {
public:
    Player(float x, float y, float speed = 200.f, int maxHp = 100)
        : GameObject(x, y, 36.f, 36.f, SKYBLUE, "player"),
          speed(speed), hp(maxHp), maxHp(maxHp),
          attackCooldown(0.f), attackInterval(0.5f) {}

    void update(float dt) override;

    int  getHp()       const { return hp; }
    int  getMaxHp()    const { return maxHp; }
    bool isAlive()     const { return hp > 0; }
    float getAttackCooldown() const { return attackCooldown; }
    float getAttackInterval() const { return attackInterval; }

    void takeDamage(int dmg);
    bool canAttack() const { return attackCooldown <= 0.f; }
    void resetAttackCooldown() { attackCooldown = attackInterval; }

    // Screen bounds clamping
    void clamp(int screenW, int screenH);

private:
    float speed;
    int   hp, maxHp;
    float attackCooldown;
    float attackInterval;

    void handleInput(float dt);
};
