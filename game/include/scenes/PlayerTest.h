#pragma once
#include "core/Scene.h"
#include "entities/PlayerShip.h"
#include "level/Level.h"
#include <raylib.h>

class PlayerTest : public Scene {
public:
    ~PlayerTest() override = default;

    void Init() override;
    void Update(float deltaTime) override;
    void FixedUpdate(float fixedDeltaTime) override;
    void Draw() override;
    void DrawDebugUI() override;
    void Unload() override;

private:
    PlayerShip ship;
    Level level;
    bool showInstructions;
};