#include "core/Scene.h"
#include "core/SceneManager.h"
#include "core/DisplayManager.h"
#include "core/Timer.h"
#include "core/DamageComponent.h"
#include "level/Level.h"
#include "entities/PlayerShip.h"
#include "entities/BaseEnemy.h"
#include "entities/PlayerSession.h"
#include "core/Spawner.h"
#include <raylib.h>
#include <imgui.h>
#include <iostream>

namespace { // Wrap the class in an anonymous namespace so we can re-use a generic class name and avoid errors.

    class ThisScene : public Scene {
    private:
        enum class State { Playing, Victory };

        static constexpr int maxLives = 3;

        ProjectileManager projectiles;
        std::vector<BaseEnemy> asteroids;
        std::vector<BaseEnemy> asteroidSpawns; //TEMP. REPLACE WITH SPAWN MANAGER
        Level level;
        bool showInstructions = false;

        State state = State::Playing;
        PlayerSession player;

        Spawner asteroidSpawner;
        Spawner turretSpawner;
        Spawner shipSpawner;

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
            asteroidSpawner = Spawner(); //Fresh spawner so a reset restarts the wave
            turretSpawner = Spawner(); //Fresh spawner so a reset restarts the wave
            shipSpawner = Spawner(); //Fresh spawner so a reset restarts the wave
            asteroidSpawner.AddSpawnPoint({ 200, 200 });
            asteroidSpawner.AddSpawnPoint({ 3640, 200 });
            asteroidSpawner.AddSpawnPoint({ 200, 1960 });
            asteroidSpawner.AddSpawnPoint({ 3640, 1960 });
            turretSpawner.AddSpawnPoint({ 100, 100 });
            turretSpawner.AddSpawnPoint({ 3740, 100 });
            turretSpawner.AddSpawnPoint({ 100, 2060 });
            turretSpawner.AddSpawnPoint({ 3740, 2060 });
            shipSpawner.AddSpawnPoint({ 1280, 2010 });
            shipSpawner.AddSpawnPoint({ 2560, 2010 });
            asteroidSpawner.AddWave({ {{"Large Asteroid", 4}}, 0.0f, 0.1f });
            turretSpawner.AddWave({ {{"Turret", 4}}, 0.0f, 0.1f });
            shipSpawner.AddWave({ {{"Chaser", 2}}, 0.0f, 0.1f });
            asteroidSpawner.Start();
            turretSpawner.Start();
            shipSpawner.Start();
        }

        // Puts everything back to its starting state. Does not touch lives.
        void ResetRound() {
            BuildLevel();
            player.Spawn(level.GetSpawn());
            projectiles.Clear();
            asteroids = asteroidSpawns;
            state = State::Playing;
        }

        bool WaveCleared() const {
            // if the JSON failed to load, there was never a wave to clear.
            if (asteroidSpawns.empty()) return false;
            return asteroids.empty();
            // Later with spawners, return asteroids.empty() && spawner.IsFinished();
        }

    public:
        ThisScene() = default;
        ~ThisScene() override = default;

        void Init() override {
            //// ANYTHING THAT NEEDS TO BE LOADED OR INITIALIZED AT SCENE START GOES HERE. ////
			player.NewGame(); //Lives reset to maxLives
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

            player.Update();
            asteroidSpawner.Update(deltaTime);
            turretSpawner.Update(deltaTime);
            shipSpawner.Update(deltaTime);

            if (IsKeyPressed(KEY_H)) {
                showInstructions = !showInstructions;
            }
            if (IsKeyPressed(KEY_R)) {
                sceneManager->ChangeScene("ScenePlayerTest");
            }
            if (IsKeyPressed(KEY_K)) {
                player.Kill();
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

            // Returns true on the tick the respawn delay ends and lives remain.
            if (player.FixedUpdate(fixedDeltaTime, projectiles)) {
                ResetRound();
            }

            projectiles.FixedUpdate(fixedDeltaTime, level);
            if (player.IsAlive()) level.Collide(player.Ship());

			for (auto& asteroid : asteroids) { //Move asteroids first
                asteroid.MoveDirInit();
                asteroid.FixedUpdate(fixedDeltaTime, player.Ship(), projectiles);
            }

			//BaseEnemy::CollideEnemies(asteroids); //Check for asteroid-asteroid collisions

            asteroidSpawner.FixedUpdate(fixedDeltaTime, player.Ship(), projectiles);   // moves every enemy the spawner owns (don't also move them below)
            turretSpawner.FixedUpdate(fixedDeltaTime, player.Ship(), projectiles);
            shipSpawner.FixedUpdate(fixedDeltaTime, player.Ship(), projectiles);

            auto& asteroids = asteroidSpawner.Enemies(); //Enemies bounce off each other
            for (size_t i = 0; i < asteroids.size(); ++i)
                for (size_t k = i + 1; k < asteroids.size(); ++k)
                    BaseEnemy::CollidePair(*asteroids[i], *asteroids[k]);

            for (auto& asteroid : asteroidSpawner.Enemies()) {
                level.AsteroidCollide(*asteroid);   // walls and level bounds collisions get final say
            }

            for (auto& turret : turretSpawner.Enemies()) {
                level.AsteroidCollide(*turret);   // walls and level bounds collisions get final say
            }

            for (auto& ship : shipSpawner.Enemies()) {
                level.AsteroidCollide(*ship);   // walls and level bounds collisions get final say
            }

            //for (auto& asteroid : asteroids) level.AsteroidCollide(asteroid); //Wall collisions checked last

            //Damage::ResolvePlayerShots(projectiles, asteroids, asteroidSpawns);

            if (state == State::Playing && Damage::ShipHitByEnemy(player.Ship(), asteroids)) {
                player.Kill();
            }

            // IsAlive() stops clearing the last asteroid mid-death from counting as a win.
            if (state == State::Playing && player.IsAlive() && WaveCleared()) {
                state = State::Victory;
            }

        }

        void Render() override {
            //// GRAPHICS/RENDERING CODE GOES HERE. ////
            //// ANYTHING THAT DRAWS PIXELS TO THE SCREEN. PRETTY SELF-EXPLANATORY. ////

            level.Draw();
            projectiles.Draw();
            player.Draw();
            //for (auto& asteroid : asteroids) asteroid.Draw();
            asteroidSpawner.Draw();
            turretSpawner.Draw();
            shipSpawner.Draw();

            player.DrawHUD();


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