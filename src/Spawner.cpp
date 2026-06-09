#include "Spawner.h"
#include "GameObjectFactory.h"
#include <cstdlib>
#include <algorithm>

void Spawner::update(float dt) {
    timer += dt;
    // Speed up spawning over time (min 0.6s)
    float currentInterval = std::max(0.6f, interval - waveCount * 0.05f);
    if (timer >= currentInterval) {
        timer = 0.f;
        spawnWave();
        waveCount++;
    }
}

std::vector<std::unique_ptr<Enemy>> Spawner::flush() {
    std::vector<std::unique_ptr<Enemy>> out;
    out.swap(pending);
    return out;
}

void Spawner::spawnWave() {
    // More enemies per wave as game goes on (max 5)
    int count = std::min(1 + waveCount / 5, 5);
    int wave  = 1 + waveCount / 10;   // enemy gets stronger every 10 waves
    for (int i = 0; i < count; ++i) {
        Vector2 pos = randomEdgePosition();
        pending.push_back(GameObjectFactory::createEnemy(pos.x, pos.y, wave));
    }
}

Vector2 Spawner::randomEdgePosition() const {
    int side = rand() % 4;
    float x, y;
    switch (side) {
        case 0: x = (float)(rand() % screenW); y = -40.f;          break; // top
        case 1: x = (float)(rand() % screenW); y = screenH + 40.f; break; // bottom
        case 2: x = -40.f;          y = (float)(rand() % screenH); break; // left
        default:x = screenW + 40.f; y = (float)(rand() % screenH); break; // right
    }
    return {x, y};
}
