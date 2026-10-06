#pragma once
#include "DisplayManager.h"
#include "SceneManager.h"

class Engine {
public:
    bool Initialize();
    void Run();
    void Shutdown();
private:
    DisplayManager display;
    SceneManager scenes;
};