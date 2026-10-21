#pragma once
#include "core/Scene.h"
#include <raylib.h>

class MenuScene : public Scene {
public:
    // Destructor is handled by the base class, use Unload() for memory cleanup
    ~MenuScene() override = default;

    void Init() override;
    void Update(float deltaTime) override;
    void FixedUpdate(float fixedDeltaTime) override;
    void Draw() override;
    void DrawDebugUI() override;
    void Unload() override;

private:
    // Game state variables
    Vector2 playerPos;
    float playerSpeed;
    Color playerColor;

    // A toggle we can control via ImGui
    bool showInstructions;

    // Framerate debug
    int targetFPS;
    bool vsyncEnabled;
};