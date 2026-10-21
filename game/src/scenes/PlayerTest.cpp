#include "scenes/PlayerTest.h"
#include "scenes/TestScene.h"
#include "core/SceneManager.h"
#include "level/Levels.h"
#include <imgui.h>

void PlayerTest::Init() {
    LoadTestLevel(level);
    ship.Init(level.GetSpawn());
    showInstructions = true;
}

void PlayerTest::Update(float deltaTime) {
    if (IsKeyPressed(KEY_H)) {
        showInstructions = !showInstructions;
    }

    // Restart: fades out and rebuilds a fresh scene
    if (IsKeyPressed(KEY_R)) {
        manager->ChangeScene(std::make_unique<PlayerTest>());
    }

    if (IsKeyPressed(KEY_SPACE)) {
        manager->ChangeScene(std::make_unique<TestScene>());
    }
}

void PlayerTest::FixedUpdate(float fixedDeltaTime) {
    ship.FixedUpdate(fixedDeltaTime);
    level.Collide(ship);
}

void PlayerTest::Draw() {
    level.Draw();

    ship.Draw();

    if (showInstructions) {
        DrawText("A/D to rotate, W to thrust", 50, 50, 40, LIGHTGRAY);
        DrawText("Press R to restart", 50, 100, 40, LIGHTGRAY);
        DrawText("Press H to hide these instructions", 50, 150, 40, LIGHTGRAY);
    }
}

void PlayerTest::DrawDebugUI() {
#ifndef NDEBUG
    ImGui::Begin("Player Scene Debug");
    ImGui::Separator();
    ImGui::Checkbox("Show Instructions", &showInstructions);
    ImGui::End();
#endif
}

void PlayerTest::Unload() {
    // Does nothing right now
}