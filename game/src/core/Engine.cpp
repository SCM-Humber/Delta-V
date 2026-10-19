#include "Core/Engine.h"
#include "core/Version.h"
#include "rlImgui/rlImGui.h"
#include <imgui.h>
#include "scenes/TestScene.h"

bool Engine::Initialize() {
    // Create the game viewport, set its internal resolution, and the window title.
    // Internal render resolution is fixed for now. Since our game's aesthetic is
    // going to be very simple, this shouldn't be an issue even at 4K. If this becomes
    // a problem I'll consider fixing it to make it dynamic. I'd rather not though.
    // NOTE: Trying this whole GitHub version numbering thing. May remove later.
    display.Initialize(3840, 2160, TextFormat("Project Middlestone [%s]", ENGINE_VERSION));

    // Setup ImGui
    rlImGuiSetup(true);

    // Set the default scene the game starts on (currently TestScene)
    scenes.ChangeScene(std::make_unique<TestScene>());
    return true;
}

void Engine::Run() {
    // Define the fixed time step for physics updates (currently 1/60 or 16.67ms)
    const float FIXED_TIME_STEP = 1.0f / 60.0f;
    // Create the accumulator
    float accumulator = 0.0f;

    // Using RayLib's WindowShouldClose() to control the game loop.
    while (!WindowShouldClose()) {
        // Get the frametime of the current frame
        float frameTime = GetFrameTime();
        // Cap frametime at 250ms so that logic and physics can still update even
        // if the framerate absolutely tanks. This prevents the "physics spiral
        // of death" where physics updates take so long to catch up that it makes
        // the next frame take even longer to draw, which makes physics updates
        // take EVEN LONGER, spiraling until the game competely stalls.
        if (frameTime > 0.25f) frameTime = 0.25f;
        // Add the current frametime to the accumulator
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
    rlImGuiShutdown();
    display.Shutdown();
}