#include "Player.h"
#include <algorithm>

void Player::update(float dt) {
    handleInput(dt);
    if (attackCooldown > 0.f) attackCooldown -= dt;
}

void Player::handleInput(float dt) {
    if (IsKeyDown(KEY_W) || IsKeyDown(KEY_UP))    position.y -= speed * dt;
    if (IsKeyDown(KEY_S) || IsKeyDown(KEY_DOWN))  position.y += speed * dt;
    if (IsKeyDown(KEY_A) || IsKeyDown(KEY_LEFT))  position.x -= speed * dt;
    if (IsKeyDown(KEY_D) || IsKeyDown(KEY_RIGHT)) position.x += speed * dt;
}

void Player::takeDamage(int dmg) {
    hp = std::max(0, hp - dmg);
    if (hp == 0) setActive(false);
}

void Player::clamp(int screenW, int screenH) {
    if (position.x < 0)                    position.x = 0;
    if (position.y < 0)                    position.y = 0;
    if (position.x + size.x > screenW)     position.x = screenW - size.x;
    if (position.y + size.y > screenH)     position.y = screenH - size.y;
}
