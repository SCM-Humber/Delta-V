//#include "scenes/TestScene.h"
//#include "core/SceneManager.h"
//#include <imgui.h>
//
//// ----------------------------------------------------------------------------
//// Init()
//// Called EXACTLY ONCE when the scene finishes fading in and becomes active.
//// Use this to load textures, audio, reset player positions, or spawn entities.
//// ----------------------------------------------------------------------------
//void TestScene::Init() {
//    // We assume a 1920x1080 virtual resolution as defined in Engine.cpp
//    playerPos = { 1920.0f / 2.0f, 1080.0f / 2.0f };
//    playerSpeed = 400.0f; // Pixels per second
//    playerColor = RED;
//    showInstructions = true;
//
//    // Query hardware for starting values
//    int currentMonitor = GetCurrentMonitor();
//    targetFPS = GetMonitorRefreshRate(currentMonitor);
//    if (targetFPS == 0) targetFPS = 60;
//
//    // Assume we start with VSync off based on our previous setup
//    vsyncEnabled = false;
//}
//
//// ----------------------------------------------------------------------------
//// Update(float deltaTime)
//// Called ONCE PER FRAME. 'deltaTime' fluctuates based on framerate.
//// Use this for input detection, UI interactions, and visual-only animations.
//// DO NOT put physics, gravity, or collision detection here.
//// ----------------------------------------------------------------------------
//void TestScene::Update(float deltaTime) {
//    // 1. Input detection (Happens instantly when the user presses the button)
//    if (IsKeyPressed(KEY_SPACE)) {
//        // Example: Swap to a new instance of this same scene to test the fade transition
//        manager->ChangeScene(std::make_unique<TestScene>());
//    }
//
//    if (IsKeyPressed(KEY_H)) {
//        showInstructions = !showInstructions;
//    }
//}
//
//// ----------------------------------------------------------------------------
//// FixedUpdate(float fixedDeltaTime)
//// Called at a FIXED RATE (e.g., 60 times a second), regardless of framerate.
//// Use this for movement, physics, collision detection, and rigid mechanics.
//// 'fixedDeltaTime' is always the same value (e.g., 0.0166f).
//// ----------------------------------------------------------------------------
//void TestScene::FixedUpdate(float fixedDeltaTime) {
//    // Continuous movement using fixed time step prevents clipping through walls
//    // if the framerate suddenly drops to 10 FPS.
//    if (IsKeyDown(KEY_W) || IsKeyDown(KEY_UP))    playerPos.y -= playerSpeed * fixedDeltaTime;
//    if (IsKeyDown(KEY_S) || IsKeyDown(KEY_DOWN))  playerPos.y += playerSpeed * fixedDeltaTime;
//    if (IsKeyDown(KEY_A) || IsKeyDown(KEY_LEFT))  playerPos.x -= playerSpeed * fixedDeltaTime;
//    if (IsKeyDown(KEY_D) || IsKeyDown(KEY_RIGHT)) playerPos.x += playerSpeed * fixedDeltaTime;
//
//    // Basic bounds checking against our 1920x1080 virtual resolution
//    if (playerPos.x < 50) playerPos.x = 50;
//    if (playerPos.x > 1920 - 50) playerPos.x = 1920 - 50;
//    if (playerPos.y < 50) playerPos.y = 50;
//    if (playerPos.y > 1080 - 50) playerPos.y = 1080 - 50;
//}
//
//// ----------------------------------------------------------------------------
//// Draw()
//// Renders the game world. 
//// Everything drawn here is drawn to the 1920x1080 RenderTexture, which is 
//// automatically scaled and letterboxed by the DisplayManager.
//// ----------------------------------------------------------------------------
//void TestScene::Draw() {
//    // Draw the player
//    DrawRectangleV({playerPos.x - 50, playerPos.y - 50}, {100, 100}, playerColor);
//
//    if (showInstructions) {
//        // These coordinates are relative to the 1920x1080 virtual space
//        DrawText("Use WASD to move", 50, 50, 40, LIGHTGRAY);
//        DrawText("Press SPACE to test scene transition", 50, 100, 40, LIGHTGRAY);
//        DrawText("Press H to hide these instructions", 50, 150, 40, LIGHTGRAY);
//    }
//}
//
//// ----------------------------------------------------------------------------
//// DrawDebugUI()
//// Renders ImGui windows.
//// This is drawn AFTER the game texture is scaled to the window. It renders at 
//// native desktop resolution, meaning your debug text is never stretched or pixelated.
//// ----------------------------------------------------------------------------
//void TestScene::DrawDebugUI() {
//#ifndef NDEBUG
//    // Create a debug panel specific to this scene
//    ImGui::Begin("Test Scene Debug");
//
//    // Display some read-only data
//    ImGui::Text("Player X: %.1f", playerPos.x);
//    ImGui::Text("Player Y: %.1f", playerPos.y);
//    
//    ImGui::Separator();
//
//    // Create interactive sliders that directly modify scene variables
//    ImGui::SliderFloat("Speed", &playerSpeed, 100.0f, 1000.0f);
//    
//    // ImGui colors are 0.0f to 1.0f floats, Raylib uses 0 to 255 bytes.
//    // We convert them to allow ImGui's color picker to alter the Raylib Color.
//    float col[3] = { playerColor.r / 255.0f, playerColor.g / 255.0f, playerColor.b / 255.0f };
//    if (ImGui::ColorEdit3("Player Color", col)) {
//        playerColor.r = (unsigned char)(col[0] * 255.0f);
//        playerColor.g = (unsigned char)(col[1] * 255.0f);
//        playerColor.b = (unsigned char)(col[2] * 255.0f);
//    }
//
//    ImGui::Checkbox("Show Instructions", &showInstructions);
//
//    ImGui::End();
//
//    // Create a new window for Performance Controls
//    ImGui::Begin("Engine Performance");
//
//    // Display real-time framerate
//    ImGui::Text("Current FPS: %d", GetFPS());
//    ImGui::Separator();
//
//    // 1. VSync Toggle
//    if (ImGui::Checkbox("Enable VSync", &vsyncEnabled)) {
//        if (vsyncEnabled) {
//            SetWindowState(FLAG_VSYNC_HINT);
//            SetTargetFPS(0); // Uncap software limit so VSync takes full control
//        }
//        else {
//            ClearWindowState(FLAG_VSYNC_HINT);
//            SetTargetFPS(targetFPS); // Restore previous software cap
//        }
//    }
//
//    // Disable the FPS slider and Uncap button if VSync is active
//    if (vsyncEnabled) ImGui::BeginDisabled();
//
//    // 2. Dynamic FPS Cap Slider
//    // ImGui returns true only on the frames the slider is actively being dragged
//    if (ImGui::SliderInt("FPS Cap", &targetFPS, 30, 240)) {
//        SetTargetFPS(targetFPS);
//    }
//
//    ImGui::SameLine();
//
//    // 3. Uncap Button
//    // Raylib uncaps the framerate entirely when you pass 0
//    if (ImGui::Button("Uncap")) {
//        targetFPS = 0;
//        SetTargetFPS(0);
//    }
//
//    if (vsyncEnabled) ImGui::EndDisabled();
//
//    ImGui::End();
//#endif
//}
//
//// ----------------------------------------------------------------------------
//// Unload()
//// Called EXACTLY ONCE when the scene has finished fading out and is about to 
//// be destroyed by the SceneManager.
//// ----------------------------------------------------------------------------
//void TestScene::Unload() {
//    // If you used LoadTexture(), LoadSound(), or LoadModel() in Init(),
//    // you MUST call UnloadTexture(), UnloadSound(), etc., here.
//    // Otherwise, VRAM will slowly fill up every time you change scenes.
//}