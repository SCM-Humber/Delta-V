#pragma once
#include <raylib.h>

class DisplayManager {
public:
    void Initialize(int targetWidth, int targetHeight, const char* title);
    void Shutdown();
    void BeginRender();
    void EndRenderAndScale();
    
    RenderTexture2D GetTarget() const { return target; }
    
private:
    RenderTexture2D target;
    int virtualWidth;
    int virtualHeight;
};