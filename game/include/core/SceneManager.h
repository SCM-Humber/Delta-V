#pragma once
#include <functional>
#include <memory>
#include <string>
#include <string_view>
#include <unordered_map>
#include "Scene.h"
#include "core/InputHandler.h"
#include "core/SoundManager.h"
#include "core/Menu.h"

class SceneManager {
public:
    // Create an alias for the SceneCreator lambda being stored in the scene registry.
    // This is mainly for readability.
    using SceneCreator = std::function<std::unique_ptr<Scene>()>;

    static void RegisterScene(std::string_view name, SceneCreator creator);

    void ChangeScene(std::string_view sceneName);

    void Init();

    void Update(float deltaTime);
    void FixedUpdate(float fixedDeltaTime);
    void Render();
    void DrawDebugUI();
    void Unload();

    // Use these to cleanly exit the game
    void QuitGame() { shouldQuit = true; }
    bool ShouldQuit() const { return shouldQuit; }

    // This one's a doozie. What this does is gets FileName out of C:/File/Path/FileName.cpp.
    // Making this static constexpr makes the compiler evaluate it at compile time before we ever create a SceneManager instance.
    static constexpr std::string_view ExtractSceneName(std::string_view filePath) {
        // Work from the end of the filepath backwards to find the last slash (forward or backward slash so it works outside Windows)
        size_t lastSlash = filePath.find_last_of("/\\");
        // We check and see if the slash was found in the filepath.
        std::string_view filename = (lastSlash == std::string_view::npos)
            // If it isn't, we just put filepath in filename wholesale.
            ? filePath
            // If it is, we create a substring that droips everything upt o and including the last slash and puts that in fiulename.
            : filePath.substr(lastSlash + 1);

        // Same as above but we're finding the last dot to get the file extension.
        size_t lastDot = filename.find_last_of('.');
        // Check to see if the dot was found.
        if (lastDot != std::string_view::npos) {
            // Since filename already has text in it, we only overwrite it with a substring that drops everything from the last dot onward.
            // Otherwise if it didn't find the dot, we let filename stay the same, falling back to whatever it already was.
            filename = filename.substr(0, lastDot);
        }
        // Return the extracted filename.
        return filename;
    }

    // Because we're using the generic class name ThisScene for scenes, SceneManager can't know what it is ahead of time.
    // By making AutoRegister a template, it allows each scene to plug ThisScene in as T at compile time.
    template <typename T>
    // By making AutoRegister a static bool, when it's called below in the REGISTER_SCENE definition, it must be evaluated by
    // the compiler at program start before main() runs. This forces the compiler to allow every scene to add itself to the
    // scene registry before the program actually begins to execute.
    static bool AutoRegister(std::string_view filePath) {
        // Derive the scene name from its filename.
        const std::string_view sceneName = ExtractSceneName(filePath);
        // Store the scene name and the lambda that creates the scene in the registry.
        RegisterScene(sceneName, []() -> std::unique_ptr<Scene> {
            return std::make_unique<T>();
            });
        // As mentioned above, this is only a bool to force it to run when the compiler evaluates REGISTER_SCENE, so return true
        return true;
    }

private:
    bool shouldQuit = false;

    std::unique_ptr<Scene> currentScene;
    std::unique_ptr<Scene> nextScene;
    std::string currentSceneName = "None";
    enum class State { PLAYING, PAUSED, FADING_OUT, FADING_IN };
    State state = State::PLAYING;
    float fadeAlpha = 0.0f;

    static std::unordered_map<std::string, SceneCreator>& GetRegistry();

    bool drawSceneSwitcher = false;
    bool drawSceneDebugUI = false;

    bool hasScanned = false;

    InputHandler input;
    SoundManager sounds;

    Menu pauseMenu = Menu(1920, 900, 640, 120);
};

// _registered_scene is a dummy variable that only exists to force the compiler to run AutoRegister when it evaluates REGISTER_SCENE
#define REGISTER_SCENE const bool _registered_scene = SceneManager::AutoRegister<ThisScene>(__FILE__)