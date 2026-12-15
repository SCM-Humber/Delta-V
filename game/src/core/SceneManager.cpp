#include "core/SceneManager.h"
#include "core/DisplayManager.h"
#include <raylib.h>
#include <imgui.h>

// DISCLAIMER: Some of this registry code goes a little over my head. I understand the basic gist of what it's
// doing, but the specifics of exactly how it accomplishes that requires knowledge of some advanced modern C++
// code stuff that I haven't properly learned yet and don't fully understand beyond a basic surface level.

// Create a map that stores the scene name as a string, and its SceneCreator lambda.
std::unordered_map<std::string, SceneManager::SceneCreator>& SceneManager::GetRegistry() {
    // The first time this runs, create the registry map. It sticks around in memory until the program ends.
    static std::unordered_map<std::string, SceneCreator> registry;
    // Every time this runs, return (a reference to) the registry map.
    return registry;
}

// When a scene calls this, add that scene's name and creator lambda to the registry.
void SceneManager::RegisterScene(std::string_view name, SceneCreator creator) {
    // Apparrently insert_or_assign can cause overwrite issues if we were using multiple subfolders to organize
    // our scenes, but that's likely out of scope for our game and shouldn't become a problem.
    GetRegistry().insert_or_assign(std::string(name), std::move(creator));
}

// Change to the named scene
void SceneManager::ChangeScene(std::string_view sceneName) {
    // Return a reference to the scene registry.
    auto& registry = GetRegistry();
    // Return an iterator that finds a scene with a matching name in the registry
    auto iterator = registry.find(std::string(sceneName));

    // Throw an error if the scene isn't found in the registry.
    if (iterator == registry.end()) {
        TraceLog(LOG_ERROR, "SCENE: Scene '%s' not found in registry!", std::string(sceneName).c_str());
        return;
    }

    // Store the scene's name in a variable so it can be used elswhere if needed (currently for Scene manager UI)
    currentSceneName = std::string(sceneName);

    // If no scene is loaded yet (startup) we load it here.
    if (!currentScene) {
        // iterator->first is sceneName, so we call iterator->second() as a function to invole the lambda stored in it.
        currentScene = iterator->second();
        // Pass a pointer to SceneManager to the scene being loaded so it can call SceneManager members.
        currentScene->sceneManager = this;
        // Initialize the scene being loaded.
        currentScene->Init();

        // We don't need to set the state to FADING_OUT since there's no previous scene loaded, so just fade in instead.
        fadeAlpha = 1.0f;
        state = State::FADING_IN;
        return;
    }

    // If there IS already a scene loaded, queue up the scene we want to switch to and set the state to FADING_OUT
    nextScene = iterator->second();
    state = State::FADING_OUT;

    // Re-initialize the pause menu to reset cursor memory between scenes.
    pauseMenu.Init();
}

void SceneManager::Init() {
    sounds.unloadSounds();
    sounds.addSounds({ SoundManager::Sounds::MenuMove, SoundManager::Sounds::MenuSelect, SoundManager::Sounds::MenuDeselect });
    sounds.loadSounds();

    pauseMenu.Init();

    pauseMenu.AddMenuItem({
        .label = "Continue",
        .action = [this]() {
            state = State::PLAYING;
        }
        });

    pauseMenu.AddMenuItem({
        .label = "Restart",
        .action = [this]() {
            ChangeScene(currentSceneName);
        }
        });

    pauseMenu.AddMenuItem({
        .label = "Main Menu",
        .action = [this]() {
            ChangeScene("SceneMainMenu");
        }
    });
}

void SceneManager::Update(float deltaTime) {
    // Define fade speed here. I may change this later to allow for variable fade speeds if wanted/needed.
    const float FADE_SPEED = 2.0f;
    
    // If the current scene state is FADING_OUT it means we're switching scenes. Fade out and load a scene like we did above.
    if (state == State::FADING_OUT) {
        // Fade out.
        fadeAlpha += FADE_SPEED * deltaTime;
        // Once the scene is fully faded out...
        if (fadeAlpha >= 1.0f) {
            fadeAlpha = 1.0f;
            // ... unload the current scene.
            if (currentScene) currentScene->Unload();
            
            // Set the queued next scene to the new current scene.
            currentScene = std::move(nextScene);
            
            // Pass a pointer to SceneManager and initialize the scene
            if (currentScene) {
                currentScene->sceneManager = this;
                currentScene->Init();
            }
            // Set the scene state to FADING_IN
            state = State::FADING_IN;
        }
    }
    // If the scene state is FADING_IN... we fade in. Duh.
    else if (state == State::FADING_IN) {
        fadeAlpha -= FADE_SPEED * deltaTime;
        if (fadeAlpha <= 0.0f) {
            fadeAlpha = 0.0f;
            // Once we're done fading, set the scene state to PLAYING
            state = State::PLAYING;
        }
    }

    // As long as the scene isn't in the middle of transitioning, run its Update() function.
    if (currentScene && state == State::PLAYING) {
        currentScene->Update(deltaTime);
    }

    if (currentScene && state == State::PAUSED) {
        pauseMenu.Update(deltaTime);

        if (input.MenuUp.Pressed()) {
            pauseMenu.MoveUp();
        }
        if (input.MenuDown.Pressed()) {
            pauseMenu.MoveDown();
        }
        if (input.MenuSelect.Pressed()) {
            pauseMenu.Select();
        }
        if (input.MenuCancel.Pressed()) {
            state = State::PLAYING;
            sounds.playSound(SoundManager::Sounds::MenuDeselect);
        }
    }

    // Set debug UI toggle inputs.
    if (IsKeyPressed(KEY_F1)) {
        drawSceneSwitcher = !drawSceneSwitcher;
    }
    if (IsKeyPressed(KEY_F3)) {
        drawSceneDebugUI = !drawSceneDebugUI;
    }

    // Toggle fullscreen using F11 or Alt+Enter
    if (IsKeyPressed(KEY_F11) || (IsKeyDown(KEY_LEFT_ALT) && IsKeyPressed(KEY_ENTER)) || (IsKeyDown(KEY_RIGHT_ALT) && IsKeyPressed(KEY_ENTER))) {
        DisplayManager::ToggleFullscreen();
    }

    // Pause the game
    if (input.GamePause.Pressed() && currentScene && currentScene->CanPause()) {
        if (state == State::PLAYING) {
            state = State::PAUSED;
            sounds.playSound(SoundManager::Sounds::MenuSelect);
        }
        else if (state == State::PAUSED) {
            state = State::PLAYING;
            sounds.playSound(SoundManager::Sounds::MenuDeselect);
        }
    }
}

void SceneManager::FixedUpdate(float fixedDeltaTime) {
    // As long as the scene isn't in the middle of transitioning, run its FixedUpdate() function.
    if (currentScene && state == State::PLAYING) {
        currentScene->FixedUpdate(fixedDeltaTime);
    }
}

void SceneManager::Render() {
    // Render the scene
    if (currentScene) currentScene->Render();
    
    // This is where the fading magic happens. If the scene state isn't PLAYING, we draw a big-ass
    // rectangle over the screen, set its color to black, and set its opacity to fadeAlpha.
    if (state != State::PLAYING && state != State::PAUSED) {
        DrawRectangle(0, 0, 4000, 4000, Fade(BLACK, fadeAlpha));
    }

    if (state == State::PAUSED) {
        DrawRectangle(0, 0, 4000, 4000, Fade(BLACK, 0.35f));
        DrawRectangle(960, 540, 1920, 1080, WHITE);
        DrawRectangle(968, 548, 1904, 1064, BLACK);
        DrawText("PAUSED", (3840 - MeasureText("PAUSED", 200)) / 2, 590, 200, WHITE);

        pauseMenu.Render();
    }
}

void SceneManager::DrawDebugUI() {
    // Setup the Scene Manager Debug UI
    ImGuiIO& io = ImGui::GetIO();
    io.FontGlobalScale = 1.0f;

    const ImGuiViewport* vp = ImGui::GetMainViewport();

    const float marginY = 16.0f;

    ImVec2 targetPos = ImVec2(
        vp->WorkPos.x + vp->WorkSize.x * 0.5f,
        vp->WorkPos.y + vp->WorkSize.y - marginY
    );

    ImGui::SetNextWindowSize(ImVec2(480.0f, -1.0f), ImGuiCond_Always);

    ImGui::SetNextWindowPos(targetPos, ImGuiCond_Always, ImVec2(0.5f, 1.0f));

    ImGuiWindowFlags flags = ImGuiWindowFlags_NoMove
        | ImGuiWindowFlags_NoResize
        | ImGuiWindowFlags_NoCollapse
        | ImGuiWindowFlags_NoTitleBar
        | ImGuiWindowFlags_NoSavedSettings;

    // Draw the Scene Manager Debug UI (toggle with F8)
    if (drawSceneSwitcher)
    {
        ImGui::Begin("Scene Manager", nullptr, flags);

        ImGui::Text("Current Scene:         (Hide: F1)");

        ImGui::BeginDisabled(state != State::PLAYING);

        ImGui::SetNextItemWidth(-1.0f);
        if (ImGui::BeginCombo("##Scene", currentSceneName.c_str())) {
            for (const auto& [name, creator] : GetRegistry()) {
                bool isSelected = (currentSceneName == name);

                if (ImGui::Selectable(name.c_str(), isSelected)) {
                    ChangeScene(name);
                }

                if (isSelected) {
                    ImGui::SetItemDefaultFocus();
                }
            }
            ImGui::EndCombo();
        }

        ImGui::EndDisabled();

        ImGui::Text("Select a scene to switch.");
        ImGui::Text("");

        ImGui::BeginDisabled(state != State::PLAYING);

        if (ImGui::Button("Reload Current Scene") && currentSceneName != "None") {
            ChangeScene(currentSceneName);
        }

        ImGui::EndDisabled();

        ImGui::End();
    }

    // Now draw the active scene's Debug UI (toggle with F3)
    if (drawSceneDebugUI)
    {
        if (currentScene) currentScene->DrawDebugUI();
    }
}

void SceneManager::Unload() {
    sounds.unloadSounds();
    // When we unload SceneManager, also unload the current scene.
    if (currentScene) {
        currentScene->Unload();
        currentScene.reset();
    }
}