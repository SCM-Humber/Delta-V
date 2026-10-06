#pragma once
#include "Scene.h"
#include <memory>

class SceneManager {
public:
    void ChangeScene(std::unique_ptr<Scene> newScene);
    void Update(float deltaTime);
    void FixedUpdate(float fixedDeltaTime);
    void Draw();
    void DrawDebugUI();
    void Unload();

private:
    std::unique_ptr<Scene> currentScene;
    std::unique_ptr<Scene> nextScene;
    enum class State { PLAYING, FADING_OUT, FADING_IN };
    State state = State::PLAYING;
    float fadeAlpha = 0.0f;
};