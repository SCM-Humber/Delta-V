#include "core/Scene.h"
#include "core/SceneManager.h"
#include "core/DisplayManager.h"
#include "level/Level.h"
#include "entities/PlayerSession.h"
#include "entities/ProjectileManager.h"
#include "core/Spawner.h"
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

        void BuildLevel() {
            level.Clear();

            // Outer border (x, y, width, height)
            level.SetBounds(40, 40, 3760, 2080);

            // Walls
            level.AddWall(1620, 880, 400, 300);
            level.AddWall(430, 620, 400, 300);
            level.AddWall(940, 1200, 400, 300);
            level.AddWall(2560, 130, 400, 300);
            level.AddWall(2400, 1600, 400, 300);
            level.AddWall(1040, 1760, 400, 300);

            // Moving Wall
            level.AddMovingWall(3200, 340, 200, 450, 3200, 1490, 200);

            // Where the player starts
            level.SetSpawn(1920, 400);
        }

        void SetupSpawner() {
            spawner = Spawner(); //Fresh spawner so a reset restarts the wave
            spawner.AddSpawnPoint({ 2600, 800 });
            spawner.AddWave({ {{"Large Asteroid", 6000}}, 2.0f, 0.1f });
            spawner.Start();
        }

        void ResetRound() {
            BuildLevel();
            SetupSpawner();
            player.Spawn(level.GetSpawn());
            projectiles.Clear();
        }

    public:
        ThisScene() = default;
        ~ThisScene() override = default;

        void Init() override {
            //// ANYTHING THAT NEEDS TO BE LOADED OR INITIALIZED AT SCENE START GOES HERE. ////

            player.NewGame();   // lives back to max
            ResetRound();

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
                level.AsteroidCollide(*asteroid);   // walls and level bounds collisions get final say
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

            if (showInstructions) {
                DrawText("A/D to rotate, W to thrust", 50, 50, 40, LIGHTGRAY);
                DrawText("Left Shift to Rotate Faster", 50, 100, 40, LIGHTGRAY);
                DrawText("Press R to restart", 50, 150, 40, LIGHTGRAY);
                DrawText("Press H to hide these instructions", 50, 200, 40, LIGHTGRAY);
            }

            DrawText(TextFormat("FPS: %d", GetFPS()), 3600, 50, 40, RED);
            DrawText(TextFormat("Num: %d", spawner.numEnemies()), 3600, 100, 40, RED);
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