#include "core/Scene.h"
#include "core/SceneManager.h"
#include "core/DisplayManager.h"
#include "core/Timer.h"
#include "core/DamageComponent.h"    
#include "level/Level.h"
#include "entities/PlayerShip.h"
#include "entities/BaseEnemy.h"
#include <raylib.h>
#include <imgui.h>
#include <iostream>

namespace { // Wrap the class in an anonymous namespace so we can re-use a generic class name and avoid errors.

    class ThisScene : public Scene {
    private:
        enum class State { Playing, Dead, GameOver, Victory };

        static constexpr int maxLives = 3;

        PlayerShip ship;
        ProjectileManager projectiles;
        std::vector<BaseEnemy> asteroids;
        std::vector<BaseEnemy> asteroidSpawns; //TEMP. REPLACE WITH SPAWN MANAGER
        Level level;
        bool showInstructions = false;

        State state = State::Playing;
        int lives = maxLives;
        Timer respawnTimer{ 1.5f };
        Vector2 deathPos = { 0, 0 };

        void BuildLevel() {
            level.Clear();

            const float W = 3840.0f, H = 2160.0f;
            const float border = 40.0f;
            level.SetBounds(border, border, W - border * 2, H - border * 2);

            // One big rectangle in the middle, Omega Race style :)
            const float wallW = 2000.0f, wallH = 800.0f;
            level.AddWall((W - wallW) * 0.5f, (H - wallH) * 0.5f, wallW, wallH);

            level.SetSpawn(W * 0.5f, 360.0f);    // top lane, centered
        }

        void LoadEnemies() {
            asteroidSpawns.clear();
            std::ifstream file("game/json/Enemies.json");
            if (!file.is_open()) {
                std::cerr << "Could not open Enemies.json\n";
                return;
            }
            try {
                json j;
                file >> j;
                if (j.contains("Enemies") && j["Enemies"].is_array()) {
                    asteroidSpawns = j["Enemies"].get<std::vector<BaseEnemy>>();
                }
            }
            catch (const json::exception& e) {
                std::cerr << "Enemies.json error: " << e.what() << "\n";
            }

            // Initial test positions
            if (asteroidSpawns.size() >= 3) {
                asteroidSpawns[0].pos = { 600.0f,  1080.0f };   // left lane
                asteroidSpawns[1].pos = { 3240.0f, 1080.0f };   // right lane
                asteroidSpawns[2].pos = { 1920.0f, 1800.0f };   // bottom lane
            }
        }

        // Puts everything back to its starting state. Does not touch lives.
        void ResetRound() {
            BuildLevel();                        
            ship.Init(level.GetSpawn());
            projectiles.Clear();
            asteroids = asteroidSpawns;          
            state = State::Playing;
        }

        void KillPlayer() {
            if (state != State::Playing) return; // ignore if already dying
            deathPos = ship.GetPos();
            ship.Kill();
            lives--;
            state = State::Dead;
            respawnTimer.Stop();
            respawnTimer.Start();
        }

        bool WaveCleared() const {
            // if the JSON failed to load, there was never a wave to clear.
            if (asteroidSpawns.empty()) return false;
            return asteroids.empty();
            // Later with spawners, return asteroids.empty() && spawner.IsFinished();
        }

        void DrawLives() const {
            for (int i = 0; i < lives; ++i) {
                float x = 3700.0f - i * 70.0f;
                float y = 110.0f;
                DrawTriangleLines({ x, y - 25 }, { x - 18, y + 18 }, { x + 18, y + 18 }, YELLOW);
            }
        }

    public:
        ThisScene() = default;
        ~ThisScene() override = default;

        void Init() override {
            //// ANYTHING THAT NEEDS TO BE LOADED OR INITIALIZED AT SCENE START GOES HERE. ////
            lives = maxLives;
            LoadEnemies();      // read the JSON once per scene load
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

            ship.Update();

            if (IsKeyPressed(KEY_H)) {
                showInstructions = !showInstructions;
            }
            if (IsKeyPressed(KEY_R)) {
                sceneManager->ChangeScene("ScenePlayerTest");
            }
            if (IsKeyPressed(KEY_K)) {
				KillPlayer();
            }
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
            ship.FixedUpdate(fixedDeltaTime, projectiles);
            projectiles.FixedUpdate(fixedDeltaTime, level);
            if (ship.IsAlive()) level.Collide(ship);

            for (auto& asteroid : asteroids) {
                asteroid.MoveDirInit();
                asteroid.FixedUpdate(fixedDeltaTime);
                level.AsteroidCollide(asteroid);
            }

            Damage::ResolvePlayerShots(projectiles, asteroids, asteroidSpawns);

            if (state == State::Playing && Damage::ShipHitByEnemy(ship, asteroids)) {
                KillPlayer();
            }

            if (state == State::Playing && WaveCleared()) {
                state = State::Victory;
            }

            if (state == State::Dead) {
                respawnTimer.Update(fixedDeltaTime);
                if (respawnTimer.isFinished()) {
                    if (lives > 0) ResetRound();
                    else state = State::GameOver;
                }
            }

        }

        void Render() override {
            //// GRAPHICS/RENDERING CODE GOES HERE. ////
            //// ANYTHING THAT DRAWS PIXELS TO THE SCREEN. PRETTY SELF-EXPLANATORY. ////

            level.Draw();
            projectiles.Draw();
            ship.Draw();
            for (auto& asteroid : asteroids) asteroid.Draw();

            DrawLives();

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