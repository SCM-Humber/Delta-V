#include "core/DisplayManager.h"
#include <algorithm>

void DisplayManager::Initialize(int width, int height, const char* title) {
    // Store viewport width and height.
    viewportWidth = width;
    viewportHeight = height;
    
    // Set window flags, starting and minimum window sizes, and window title
    SetConfigFlags(FLAG_WINDOW_RESIZABLE | FLAG_VSYNC_HINT);
    InitWindow(1280, 720, title);
    //ToggleBorderlessWindowed();
    SetExitKey(KEY_NULL);
    SetWindowMinSize(640, 360);

    // Create a texture with the viewport dimensions to draw the viewport to.
    viewport = LoadRenderTexture(viewportWidth, viewportHeight);
    // Set viewport filtering to bilinear.
    SetTextureFilter(viewport.texture, TEXTURE_FILTER_BILINEAR);

    // Load the universal database file at runtime
    char* mappings = LoadFileText("game/json/gamecontrollerdb.txt");
    if (mappings != nullptr) {
        int count = SetGamepadMappings(mappings);
        TraceLog(LOG_INFO, "Loaded %d controller mappings from file.", count);
        UnloadFileText(mappings); // Free memory once applied
    } else {
        TraceLog(LOG_WARNING, "game/json/gamecontrollerdb.txt not found. Using default mappings.");
    }
}

void DisplayManager::Shutdown() {
    // Clean your damn room.
    UnloadRenderTexture(viewport);
    CloseWindow();
}

void DisplayManager::BeginRender() {
    // Set viewport as the render target
    BeginTextureMode(viewport);
    // Clear the viewport background
    ClearBackground(BLACK);
}

void DisplayManager::EndRenderAndScale() {
    // Unset the viewport as the render target.
    EndTextureMode();
    
    // Scale a rectangle proportionally to the window to create target dimenions to draw the viewport to.
    // This maintains the viewport's aspect ratio at 16:9 so it doesn't stretch.
    float scale = std::min((float)GetScreenWidth() / viewportWidth, (float)GetScreenHeight() / viewportHeight);
    // Create a target rectangle for the viewport.
    Rectangle source = { 0.0f, 0.0f, (float)viewportWidth, (float)-viewportHeight };
    // Scale the rectangle to the window.
    Rectangle dest = {
        (GetScreenWidth() - (viewportWidth * scale)) * 0.5f,
        (GetScreenHeight() - (viewportHeight * scale)) * 0.5f,
        viewportWidth * scale,
        viewportHeight * scale
    };
    
    // Draw the viewport using the target dimensions defined above.
    DrawTexturePro(viewport.texture, source, dest, {0, 0}, 0.0f, WHITE);

    // NOTE: Unfortunately there's a visual bug caused by how Raylib handles window resizing where the
    // viewport stretches to fit the window until you stop resizing it, at which point it resizes properly.
    // There's a way to fix this, but it involves interacting with GLFW directly, which I'm not doing.
}

void DisplayManager::ToggleFullscreen() {
    // Toggle borderless windowed mode.
    // if I add dynamic internal resolution scaling later, I'll update this to support exclusive fullscreen too.
    ToggleBorderlessWindowed();
}

bool DisplayManager::IsFullscreen() {
    // Return true if borderless windowed mode is active.
    return IsWindowState(FLAG_BORDERLESS_WINDOWED_MODE);
}