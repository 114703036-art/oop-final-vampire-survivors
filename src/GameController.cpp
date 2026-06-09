#include "GameController.h"
#include "raylib.h"

GameController::GameController(int screenW, int screenH, const char* title)
    : screenW(screenW), screenH(screenH),
      world(screenW, screenH)
{
    InitWindow(screenW, screenH, title);
    SetTargetFPS(60);
}

GameController::~GameController() {
    CloseWindow();
}

void GameController::run() {
    while (!WindowShouldClose()) {
        float dt = GetFrameTime();
        world.update(dt);
        Renderer::drawWorld(world);
    }
}
