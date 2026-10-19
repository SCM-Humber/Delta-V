#include "core/DisplayManager.h"
#include <algorithm>

void DisplayManager::Initialize(int width, int height, const char* title) {
    viewportWidth = width;
    viewportHeight = height;
    
    SetConfigFlags(FLAG_WINDOW_RESIZABLE | FLAG_VSYNC_HINT);
    InitWindow(1920, 1080, title); // Starting window size
    SetWindowMinSize(640, 360);

    
    
    viewport = LoadRenderTexture(viewportWidth, viewportHeight);
    SetTextureFilter(viewport.texture, TEXTURE_FILTER_BILINEAR);
}

void DisplayManager::Shutdown() {
    UnloadRenderTexture(viewport);
    CloseWindow();
}

void DisplayManager::BeginRender() {
    BeginTextureMode(viewport);
    ClearBackground(BLACK);
}

void DisplayManager::EndRenderAndScale() {
    EndTextureMode();
    
    float scale = std::min((float)GetScreenWidth() / viewportWidth, (float)GetScreenHeight() / viewportHeight);
    Rectangle source = { 0.0f, 0.0f, (float)viewportWidth, (float)-viewportHeight };
    Rectangle dest = {
        (GetScreenWidth() - (viewportWidth * scale)) * 0.5f,
        (GetScreenHeight() - (viewportHeight * scale)) * 0.5f,
        viewportWidth * scale,
        viewportHeight * scale
    };
    
    DrawTexturePro(viewport.texture, source, dest, {0, 0}, 0.0f, WHITE);
}