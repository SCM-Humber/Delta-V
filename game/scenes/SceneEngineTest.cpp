#include "core/Scene.h"
#include "core/SceneManager.h"
#include "core/DisplayManager.h"
#include "core/DamageComponent.h"   
#include "level/Level.h"
#include "entities/PlayerSession.h"
#include "entities/ProjectileManager.h"
#include "core/Spawner.h"
#include "core/Timer.h"
#include <raylib.h>
#include <imgui.h>
#include <iostream>

namespace { // Wrap the class in an anonymous namespace so we can re-use a generic class name and avoid errors.

    class ThisScene : public Scene {
    private:
        PlayerSession player;
        Level level;
        ProjectileManager projectiles;
        bool showInstructions = true;
        Spawner spawner;
        enum class State { Playing, Dead, GameOver, Victory };
        static constexpr int maxLives = 3;

        void BuildLevel() {
            level.Clear();
            spawner.Clear();

            const float W = 3840.0f, H = 2160.0f;
            const float border = 40.0f;
            level.SetBounds(border, border, W - border * 2, H - border * 2);

            level.SetSpawn(1920, 400);
            player.Spawn(level.GetSpawn());

            // Walls
            level.AddWall(1620, 880, 400, 300);
            level.AddWall(430, 620, 400, 300);
            level.AddWall(940, 1200, 400, 300);
            level.AddWall(2560, 130, 400, 300);
            level.AddWall(2400, 1600, 400, 300);
            level.AddWall(1040, 1760, 400, 300);

            //                                    based on top left
            // Moving Wall        x    y    w    h    toX   toY  speed
            level.AddMovingWall(3200, 340, 200, 450, 3200, 1490, 200);
        }

        void SetupSpawner() {
            spawner = Spawner(); //Fresh spawner so a reset restarts the wave
            spawner.AddSpawnPoint({ 2600, 800 });
            spawner.AddSpawnPoint({ 900, 600 });
            spawner.AddWave({
                {{"Large Asteroid", 2}, { "Medium Asteroid", 3 }}, // groups { enemyName, amnt to spawn }
                2.0f, // start delay
                0.5f // spawnInterval
                });
            spawner.AddWave({
                {{"Large Asteroid", 4}, { "Medium Asteroid", 5 }}, // groups { enemyName, amnt to spawn }
                2.0f, // start delay
                0.5f // spawnInterval
                });
            spawner.Start();
        }

        void ResetRound() {
            BuildLevel();
            SetupSpawner();
            player.Spawn(level.GetSpawn());
            projectiles.Clear();
            state = State::Playing;
        }

        bool WaveCleared() const {
            // if the JSON failed to load, there was never a wave to clear.
            if (spawner.IsFinished()) return false;
            return spawner.IsFinished();
            // Later with spawners, return asteroids.empty() && spawner.IsFinished();
        }

        void DrawLives() const {
            for (int i = 0; i < maxLives; ++i) {
                float x = 3700.0f - i * 70.0f;
                float y = 110.0f;
                DrawTriangleLines({ x, y - 25 }, { x - 18, y + 18 }, { x + 18, y + 18 }, YELLOW);
            }
        }
    public:
        State state = State::Playing;
        int lives = maxLives;
        Timer respawnTimer{ 1.5f };
        Vector2 deathPos = { 0, 0 };

        void Init() override {
            //// ANYTHING THAT NEEDS TO BE LOADED OR INITIALIZED AT SCENE START GOES HERE. ////
            player.NewGame(); //Lives reset to maxLives
            BuildLevel();
            SetupSpawner();
        }

        void Update(float deltaTime) override {
            // Lambda for deltaTime, allowing us to time-scale values like dt(5.0f) instead of 5.0f * deltaTime.
            auto dt = [deltaTime](auto val) {
                // if the type of val is Vector2...
                if constexpr (std::is_same_v<decltype(val), Vector2>) {
                    // ... multiply both X and Y by deltaTime inside the vector.
                    return Vector2{ val.x * deltaTime, val.y * deltaTime };
                }
                else {
                    // Otherwise just multiply val by deltaTime.
                    return val * deltaTime;
                }
                };

            //// REGULAR GAME LOGIC UPDATES GO HERE. ////
            //// IF YOU'RE NOT SURE WHERE TO PUT SOMETHING, PUT IT HERE. IT CAN BE MOVED LATER IF NEEDED. ////

            player.Update();

            if (IsKeyPressed(KEY_H)) {
                showInstructions = !showInstructions;
            }
            if (IsKeyPressed(KEY_R)) {
                sceneManager->ChangeScene("SceneEngineTest");
            }
            if (IsKeyPressed(KEY_K)) {
                player.Kill();
            }

            spawner.Update(deltaTime);
        }


        void FixedUpdate(float fixedDeltaTime) override {
            // Lambda, same as above, but this time using fixedDeltaTime. Lets us use dt(5.0f) instead of 5.0f * fixedDeltaTime.
            auto dt = [fixedDeltaTime](auto val) {
                if constexpr (std::is_same_v<decltype(val), Vector2>) { return Vector2{ val.x * fixedDeltaTime, val.y * fixedDeltaTime }; }
                else { return val * fixedDeltaTime; }
                };

            //// PHYSICS AND COLLISIONS GO HERE. ////
            //// ANY OTHER FRAMERATE-SENSITIVE LOGIC SHOULD GO HERE TOO. IF IN DOUBT, PUT IT IN UPDATE INSTEAD. ////

            level.FixedUpdate(fixedDeltaTime);

            if (player.FixedUpdate(fixedDeltaTime, projectiles)) {
                ResetRound();
            }

            projectiles.FixedUpdate(fixedDeltaTime, level);
            if (player.IsAlive()) level.Collide(player.Ship());

            spawner.FixedUpdate(fixedDeltaTime, player.Ship(), projectiles);   // moves every enemy the spawner owns (don't also move them below)

            auto& enemies = spawner.Enemies(); //Enemies bounce off each other
            for (size_t i = 0; i < enemies.size(); ++i)
                for (size_t k = i + 1; k < enemies.size(); ++k)
                    BaseEnemy::CollidePair(*enemies[i], *enemies[k]);

            for (auto& asteroid : spawner.Enemies()) {
                level.AsteroidCollide(*asteroid);   // walls and level bounds
            }

            Damage::ResolvePlayerShots(projectiles, spawner.Enemies());
            if (Damage::ShipHitByEnemy(player.Ship(), spawner.Enemies())) {
                player.Kill();
            }

            if (state == State::Playing && spawner.IsFinished()) {
                state = State::Victory;
            }

            if (state == State::Dead) {
                respawnTimer.Update(fixedDeltaTime);
                if (respawnTimer.isFinished()) {
                    if (maxLives > 0) ResetRound();
                    else state = State::GameOver;
                }
            }
        }


        void Render() override {
            //// GRAPHICS/RENDERING CODE GOES HERE. ////
            //// ANYTHING THAT DRAWS PIXELS TO THE SCREEN. PRETTY SELF-EXPLANATORY. ////

            level.Draw();
            spawner.Draw();
            projectiles.Draw();
            player.Draw();

            player.DrawHUD();

            if (state == State::Dead) {
                float t = respawnTimer.getProgress();
                DrawCircleLinesV(deathPos, 20.0f + t * 160.0f, Fade(YELLOW, 1.0f - t));
            }

            if (state == State::GameOver) {
                const char* msg = "GAME OVER";
                const char* sub = "Press R to restart";
                DrawRectangle(960, 850, 1920, 400, BLACK);
                DrawRectangleLines(960, 850, 1920, 400, YELLOW);

                DrawText(msg, (3840 - MeasureText(msg, 200)) / 2, 900, 200, RED);
                DrawText(sub, (3840 - MeasureText(sub, 80)) / 2, 1150, 80, LIGHTGRAY);
            }

            if (state == State::Victory) {
                const char* msg = "VICTORY!";
                const char* sub = "Press R to play again";
                DrawRectangle(960, 850, 1920, 400, BLACK);
                DrawRectangleLines(960, 850, 1920, 400, YELLOW);

                DrawText(msg, (3840 - MeasureText(msg, 200)) / 2, 900, 200, GREEN);
                DrawText(sub, (3840 - MeasureText(sub, 80)) / 2, 1150, 80, LIGHTGRAY);
            }

            if (showInstructions) {
                DrawText("A/D to rotate, W to thrust", 50, 50, 40, LIGHTGRAY);
                DrawText("Left Shift to Rotate Faster", 50, 100, 40, LIGHTGRAY);
                DrawText("Press R to restart", 50, 150, 40, LIGHTGRAY);
                DrawText("Press H to hide these instructions", 50, 200, 40, LIGHTGRAY);
            }
        }

        void DrawDebugUI() override {
            //// ANY DEBUG UI ELEMENTS GO HERE. ////
            //// THIS CAN BE GRAPHICS DRAWN TO THE SCREEN NORMALLY, OR IMGUI PANELS. ////
            //// NOTE THAT ANYTHING IN HERE WILL NOT APPEAR IN RELEASE BUILDS OF THE GAME. ////

#ifndef NDEBUG
            ImGui::Begin("Player Scene Debug");
            ImGui::Separator();
            ImGui::Checkbox("Show Instructions", &showInstructions);
            ImGui::End();
#endif
        }

        void Unload() override {
            //// IF YOU EXPLICITLY LOAD ANYTHING ANYWHERE, MAKE SURE TO UNLOAD IT HERE. ////

        }
    };

    // Add the scene to a registry at program start before main() runs so we have a list of every scene available.
    // The advantage to doing it this way is we don't have to include every new scene in SceneManager as we add them.
    // And since we're also using the generic ThisScene class name, we don't have to rename the scene class, or specify
    // the name of this scene anywhere. it's all handled at program start and derived from the filename of the scene.
    // Add to that doing all of the header declaration in the .cpp file, and we have a single-file solution for adding
    // new scenes that doesn't require anything more than copying SceneTemplate.cpp and renaming it.
    REGISTER_SCENE;

}