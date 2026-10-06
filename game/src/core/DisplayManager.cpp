#include "core/DisplayManager.h"
#include <algorithm>

void DisplayManager::Initialize(int width, int height, const char* title) {
    virtualWidth = width;
    virtualHeight = height;
    
    SetConfigFlags(FLAG_WINDOW_RESIZABLE | FLAG_VSYNC_HINT);
    InitWindow(1280, 720, title); // Starting window size
    SetWindowMinSize(640, 360);

    
    
    target = LoadRenderTexture(virtualWidth, virtualHeight);
    SetTextureFilter(target.texture, TEXTURE_FILTER_BILINEAR);
}

void DisplayManager::Shutdown() {
    UnloadRenderTexture(target);
    CloseWindow();
}

void DisplayManager::BeginRender() {
    BeginTextureMode(target);
    ClearBackground(BLACK);
}

void DisplayManager::EndRenderAndScale() {
    EndTextureMode();
    
    float scale = std::min((float)GetScreenWidth() / virtualWidth, (float)GetScreenHeight() / virtualHeight);
    Rectangle source = { 0.0f, 0.0f, (float)virtualWidth, (float)-virtualHeight };
    Rectangle dest = {
        (GetScreenWidth() - (virtualWidth * scale)) * 0.5f,
        (GetScreenHeight() - (virtualHeight * scale)) * 0.5f,
        virtualWidth * scale,
        virtualHeight * scale
    };
    
    DrawTexturePro(target.texture, source, dest, {0, 0}, 0.0f, WHITE);
}