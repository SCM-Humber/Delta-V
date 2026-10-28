#pragma once
#include <raylib.h>

class DisplayManager {
public:
    void Initialize(int targetWidth, int targetHeight, const char* title);
    void Shutdown();
    void BeginRender();
    void EndRenderAndScale();

    static void ToggleFullscreen();
    static bool IsFullscreen();
    
    RenderTexture2D GetTarget() const { return viewport; }
    
private:
    RenderTexture2D viewport;
    int viewportWidth;
    int viewportHeight;
};