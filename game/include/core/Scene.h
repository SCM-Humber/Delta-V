#pragma once

// Forward declare to avoid circular include errors
class SceneManager; 

class Scene {
protected:
    // Available to all derived scenes
    SceneManager* manager = nullptr; 

public:
    virtual ~Scene() = default;
    
    // Called by the SceneManager immediately after creation
    void SetManager(SceneManager* mgr) { manager = mgr; }

    virtual void Init() = 0;
    virtual void Update(float deltaTime) = 0;
    virtual void FixedUpdate(float fixedDeltaTime) = 0;
    virtual void Draw() = 0;
    virtual void DrawDebugUI() {} 
    virtual void Unload() = 0;
};