#pragma once
#include <memory>
#include <vector>
#include "Enemy.h"

// Controls periodic enemy spawning around the screen edges
class Spawner {
public:
    Spawner(int screenW, int screenH, float interval = 2.f)
        : screenW(screenW), screenH(screenH),
          interval(interval), timer(0.f), waveCount(0) {}

    void update(float dt);

    // Returns newly spawned enemies this frame (may be empty)
    std::vector<std::unique_ptr<Enemy>> flush();

private:
    int   screenW, screenH;
    float interval, timer;
    int   waveCount;

    std::vector<std::unique_ptr<Enemy>> pending;

    void spawnWave();
    Vector2 randomEdgePosition() const;
};
