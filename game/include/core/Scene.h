#pragma once

// Forward declare to avoid circular include errors
class SceneManager; 

class Scene {
protected:
    // Holds a pointer to SceneManager so it can be called for scene transitions.
    SceneManager* sceneManager = nullptr;

    // This allows SceneManager to access Private and Protected members of scenes if needed.
    friend class SceneManager;

    // Flag to determine if scene can be paused
    bool pausable = true;

public:
    virtual ~Scene() = default;

    virtual void Init() = 0;
    virtual void Update(float deltaTime) = 0;
    virtual void FixedUpdate(float fixedDeltaTime) = 0;
    virtual void Render() = 0;
    virtual void DrawDebugUI() {};
    virtual void Unload() = 0;

    virtual bool CanPause() { return pausable; };
};