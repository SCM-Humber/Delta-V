#include "core/SceneManager.h"
#include <raylib.h>

void SceneManager::ChangeScene(std::unique_ptr<Scene> newScene) {
    nextScene = std::move(newScene);
    state = State::FADING_OUT;
}

void SceneManager::Update(float deltaTime) {
    const float FADE_SPEED = 2.0f;
    
    if (state == State::FADING_OUT) {
        fadeAlpha += FADE_SPEED * deltaTime;
        if (fadeAlpha >= 1.0f) {
            fadeAlpha = 1.0f;
            if (currentScene) currentScene->Unload();
            
            currentScene = std::move(nextScene);
            
            if (currentScene) {
                currentScene->SetManager(this); // <-- INJECT THE POINTER HERE
                currentScene->Init();
            }
            state = State::FADING_IN;
        }
    }
    else if (state == State::FADING_IN) {
        fadeAlpha -= FADE_SPEED * deltaTime;
        if (fadeAlpha <= 0.0f) {
            fadeAlpha = 0.0f;
            state = State::PLAYING;
        }
    }

    if (currentScene && state == State::PLAYING) {
        currentScene->Update(deltaTime);
    }
}

void SceneManager::FixedUpdate(float fixedDeltaTime) {
    if (currentScene && state == State::PLAYING) {
        currentScene->FixedUpdate(fixedDeltaTime);
    }
}

void SceneManager::Draw() {
    if (currentScene) currentScene->Draw();
    
    if (state != State::PLAYING) {
        DrawRectangle(0, 0, 4000, 4000, Fade(BLACK, fadeAlpha));
    }
}

void SceneManager::DrawDebugUI() {
    if (currentScene) currentScene->DrawDebugUI();
}

void SceneManager::Unload() {
    if (currentScene) {
        currentScene->Unload();
        currentScene.reset();
    }
}