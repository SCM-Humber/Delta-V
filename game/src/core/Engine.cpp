#include "Core/Engine.h"
#include "core/Version.h"
#include "rlImgui/rlImGui.h"
#include <imgui.h>

// Scenes to include
#include "scenes/TestScene.h"

bool Engine::Initialize() {
    display.Initialize(1920, 1080, TextFormat("Project Middlestone [%s]", ENGINE_VERSION));

    // When in debug mode, render the debug UI
    #ifndef NDEBUG
        rlImGuiSetup(true);
    #endif

    scenes.ChangeScene(std::make_unique<TestScene>());
    return true;
}

void Engine::Run() {
    const float FIXED_TIME_STEP = 1.0f / 60.0f;
    float accumulator = 0.0f;

    while (!WindowShouldClose()) {
        float frameTime = GetFrameTime();
        if (frameTime > 0.25f) frameTime = 0.25f; // Prevent spiral of death
        accumulator += frameTime;

        // 1. Physics & Logic Updates
        while (accumulator >= FIXED_TIME_STEP) {
            scenes.FixedUpdate(FIXED_TIME_STEP);
            accumulator -= FIXED_TIME_STEP;
        }
        scenes.Update(frameTime);

        // 2. Rendering
        BeginDrawing();
        ClearBackground(BLACK);
        
        display.BeginRender();
            scenes.Draw();
        display.EndRenderAndScale();
        
        // 3. ImGui on top at native resolution
        #ifndef NDEBUG
            rlImGuiBegin();
                scenes.DrawDebugUI();
            rlImGuiEnd();
        #endif

            EndDrawing();
    }
}

void Engine::Shutdown() {
    scenes.Unload();
    #ifndef NDEBUG
        rlImGuiShutdown();
    #endif
    display.Shutdown();
}