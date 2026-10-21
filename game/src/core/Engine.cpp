#include "Core/Engine.h"
#include "core/Version.h"
#include "rlImgui/rlImGui.h"
#include <imgui.h>
#include "scenes/TestScene.h"
#include "scenes/MenuScene.h"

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

        // Once the accumulator becomes greater than the fixed tickrate...
        while (accumulator >= FIXED_TIME_STEP) {
            // ... run the current scene's FixedUpdate and pass it FIXED_TIME_STEP ...
            scenes.FixedUpdate(FIXED_TIME_STEP);
            // ... and then subtract FIXED_TIME_STEP from the accumulator.
            accumulator -= FIXED_TIME_STEP;
        } // Loop until the accumulator is no longer greater than the fixed tickrate.

        // Run the current scene's normal on-frame update function.
        scenes.Update(frameTime);

        // Begin rendering with Raylib and clear the screen.
        BeginDrawing();
        ClearBackground(BLACK);
        
        // Create the display viewport.
        display.BeginRender();
            // Render everything here to the display viewport.
            // In this case we're calling the current scene's Render function.
            scenes.Draw();
        // Finalize the display viewport, and then scale it proportionally to the window.
        display.EndRenderAndScale();
        
        // Debug functions we don't want available in release builds go in here.
        #ifndef NDEBUG
            // Initialize ImGui
            rlImGuiBegin();
                // Render the current scene's debug UI.
                scenes.DrawDebugUI();
            rlImGuiEnd();
        #endif

        // End Raylib rendering
        EndDrawing();
    }
}

void Engine::Shutdown() {
    // Clean everything up so the game doesn't memory leak and explode.
    scenes.Unload();
    rlImGuiShutdown();
    display.Shutdown();
}