#include "Core/Engine.h"
#include "core/Version.h"
#include "rlImgui/rlImGui.h"
#include <imgui.h>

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
    scenes.ChangeScene("SceneTemplate");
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

        // As long as the accumulator is greater than the fixed time step...
        while (accumulator >= FIXED_TIME_STEP) {
            // ... run the fixed update loop, passing in the fixed time step as deltaTime ...
            scenes.FixedUpdate(FIXED_TIME_STEP);
            // ... and then subtract the fixed time step from the accumulator.
            accumulator -= FIXED_TIME_STEP;
        }
        // Run the regular update loop every frame, passing in frameTime as deltaTime.
        scenes.Update(frameTime);

        // Begin drawing to the screen.
        BeginDrawing();
        // Clear the screen.
        ClearBackground(BLACK);
        
        // begin drawing to the viewport.
        display.BeginRender();
            // Run the scene's render loop.
            scenes.Render();
        // Finish drawing to the viewport and scale it.
        display.EndRenderAndScale();
        
        // Only draw the debug UI on debug builds of the game.
        // Release builds ignore this block.
        #ifndef NDEBUG
            rlImGuiBegin();
                scenes.DrawDebugUI();
            rlImGuiEnd();
        #endif

        // Stop drawing to the sceen.
        EndDrawing();
    }
}

void Engine::Shutdown() {
    // Cleanup before shutdown.
    scenes.Unload();
    rlImGuiShutdown();
    display.Shutdown();
}