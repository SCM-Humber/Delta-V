#include "core/DisplayManager.h"
#include <algorithm>

void DisplayManager::Initialize(int width, int height, const char* title) {
    // Set the viewport resolution passed in from engine.
    viewportWidth = width;
    viewportHeight = height;
    
    // Set window flags.
    SetConfigFlags(FLAG_WINDOW_RESIZABLE | FLAG_VSYNC_HINT);
    // Starting window size. Plan to make this save/load from a config file later.
    InitWindow(1280, 720, title);
    // Minimum window size. This might change later.
    SetWindowMinSize(640, 360);

    // Create a render texture (framebuffer) and render the viewport onto it.
    viewport = LoadRenderTexture(viewportWidth, viewportHeight);
    // Set viewport scaling to bilinear so it scales smoothly to fit the window/screen.
    SetTextureFilter(viewport.texture, TEXTURE_FILTER_BILINEAR);
}

void DisplayManager::Shutdown() {
    // Clean your damn room.
    UnloadRenderTexture(viewport);
    CloseWindow();
}

void DisplayManager::BeginRender() {
    // Change the default render target to the scalable framebuffer.
    BeginTextureMode(viewport);
    // Clear the framebuffer.
    ClearBackground(BLACK);
}

void DisplayManager::EndRenderAndScale() {
    // Stop rendering to the framebuffer so we can manipulate it and draw it to the window.
    EndTextureMode();
    
    // Determine whether we're fitting the viewport to the window by width or height,
    // whichever is smaller relative to the window size.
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

    // Draw the viewport to the target rectangle.
    DrawTexturePro(viewport.texture, source, dest, {0, 0}, 0.0f, WHITE);
}