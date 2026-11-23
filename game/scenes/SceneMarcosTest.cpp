#include "core/Scene.h"
#include "core/SceneManager.h"
#include "core/DisplayManager.h"
#include "level/Level.h"
#include "entities/PlayerShip.h"
#include "entities/BaseEnemy.h"
#include "entities/Asteroids.h"
#include "entities/ShipEnemy.h"
#include "entities/Turret.h"
#include <raylib.h>
#include <imgui.h>
#include <iostream>

namespace { // Wrap the class in an anonymous namespace so we can re-use a generic class name and avoid errors.

    class ThisScene : public Scene {
    private:
        PlayerShip ship;
        ProjectileManager projectiles;
        std::vector<Asteroids> asteroids;
        ShipEnemy chaserShip;
        Turret theShooter;
        Level level;
        bool showInstructions = true;

    public:
        ThisScene() = default;
        ~ThisScene() override = default;

        void Init() override {
            //// ANYTHING THAT NEEDS TO BE LOADED OR INITIALIZED AT SCENE START GOES HERE. ////
            level.Clear();

            // Outer border (x, y, width, height)
            level.SetBounds(40, 40, 3760, 2080);

            // Walls
            level.AddWall(1620, 880, 600, 400);   // center block
            level.AddWall(600, 600, 600, 120);   // upper-left bar
            level.AddWall(2640, 1440, 600, 120);   // lower-right bar

            // Where the player starts
            level.SetSpawn(1920, 400);
            ship.Init(level.GetSpawn());

            // Load from JSON file
            std::ifstream file("game/json/Enemies.json");

            if (file.is_open()) {
                json j;
                file >> j;

                //Check if the "Enemies" array exists and has at least one element
                if (j.contains("Enemies") && j["Enemies"].is_array() && !j["Enemies"].empty()) {
                    //makes an iterator 
                    const auto& enemies = j["Enemies"];

                    //Safely determine the limit (3, or fewer if the array is smaller)
                   size_t count = std::min<size_t>(3, enemies.size());

                    //makes all 3 asteroids (first 3 items in json)
                    asteroids = std::vector<Asteroids>(enemies.begin(), enemies.begin() + 3);

                    chaserShip = enemies[3].get<ShipEnemy>();

                    theShooter = enemies[4].get<Turret>();

                    std::cout << "Successfully loaded: " << asteroids.size() << " enemies\n";
                }

                file.close();
            }
            else {
                std::cerr << "Could not open enemies.json\n";
            }

            //Initial test positions
            asteroids[0].pos = { 1000.0f, 1000.0f };
            asteroids[1].pos = { 1000.0f, 500.0f };
            asteroids[2].pos = { 1000.0f, 1400.0f };
            chaserShip.pos = { 2000.0f, 500.0f };
            theShooter.pos = { 2600.0f, 500.0f };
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
            level.Collide(ship);
            for (auto& asteroid : asteroids) {
                asteroid.FixedUpdate(fixedDeltaTime);
                level.AsteroidCollide(asteroid);
            }
            chaserShip.FixedUpdate(fixedDeltaTime);
            chaserShip.ChasePlayer(ship);
            level.AsteroidCollide(chaserShip);
            theShooter.LookAtPlayer(ship);
            theShooter.TurretFixedUpdate(fixedDeltaTime, projectiles);
            level.AsteroidCollide(theShooter);
        }

        void Render() override {
            //// GRAPHICS/RENDERING CODE GOES HERE. ////
            //// ANYTHING THAT DRAWS PIXELS TO THE SCREEN. PRETTY SELF-EXPLANATORY. ////

            level.Draw();
            projectiles.Draw();
            ship.Draw();

            for (auto& asteroid : asteroids) {
                asteroid.Draw();
            }

            chaserShip.Draw();

            theShooter.Draw();

            if (showInstructions) {
                DrawText("A/D to rotate, W to thrust", 50, 50, 40, LIGHTGRAY);
                DrawText("Press R to restart", 50, 100, 40, LIGHTGRAY);
                DrawText("Press H to hide these instructions", 50, 150, 40, LIGHTGRAY);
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