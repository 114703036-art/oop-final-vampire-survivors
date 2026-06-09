#pragma once
#include "GameWorld.h"
#include "Renderer.h"

// Top-level controller: owns the window and drives the main loop
class GameController {
public:
    GameController(int screenW, int screenH, const char* title);
    ~GameController();
    void run();

private:
    int screenW, screenH;
    GameWorld world;
};
