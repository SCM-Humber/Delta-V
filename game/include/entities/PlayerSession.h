#pragma once
#include <raylib.h>
#include "entities/PlayerShip.h"
#include "entities/ProjectileManager.h"
#include "core/Timer.h"

class PlayerSession {
public:
    enum class State { Alive, Dead, GameOver };

    void NewGame();
    void Spawn(Vector2 pos);
    void Update();
    // Call from Scene::FixedUpdate. Returns true on the tick the respawn delay
    // ends and lives remain, which is the scene's cue to reset the round.
    bool FixedUpdate(float dt, ProjectileManager& proj);
    void Kill();                          
    void Draw(); // ship + death vfx
    void DrawHUD(); // lives + game over text

    bool IsAlive() const { return state == State::Alive; }
    bool IsGameOver() const { return state == State::GameOver; }
    int  Lives() const { return lives; }
    PlayerShip& Ship() { return ship; }
    const PlayerShip& Ship() const { return ship; }

private:
    static constexpr int maxLives = 3;

    PlayerShip ship;
    State state = State::Alive;
    int lives = maxLives;
    Timer respawnTimer{ 1.5f };
    Vector2 deathPos = { 0, 0 };
};