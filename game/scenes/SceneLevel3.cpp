#include "core/Scene.h"
#include "core/SceneManager.h"
#include "core/DisplayManager.h"
#include "core/InputHandler.h"
#include "core/DamageComponent.h"
#include "core/Spawner.h"
#include "core/Timer.h"
#include "core/Ease.h"
#include "level/Level.h"
#include "entities/PlayerShip.h"
#include "entities/BaseEnemy.h"
#include "entities/PlayerSession.h"
#include <raylib.h>
#include <imgui.h>
#include <math.h>
// Need these for looping over multiple enemy spawners together
#include <ranges>
#include <span>

namespace { // Wrap the class in an anonymous namespace so we can re-use a generic class name and avoid errors.

    class ThisScene : public Scene {
    private:
        // Initialize player state
        enum class State { Playing, Victory };
        State state = State::Playing;
        InputHandler input;

        // Create game objects
        PlayerSession player;
        ProjectileManager projectiles;
        std::vector<BaseEnemy*> enemies; // Vector of all enemies for group-looping
        Spawner asteroid;
        Spawner turret;
        Spawner chaser;
        Level level;

        //Initialize wait timer
        float waitDuration = 1.5f;
        Timer waitTimer = Timer(waitDuration);

        //To make mixed-enemy waves.
        size_t spawnWave = 0;
        bool allWavesFinished = false;
        bool notificationDismissed = false;

        // Debug flags
        bool PlayerInvincible = false;

        void SpawnEnemies() {
            // This should ensure that SpawnEnemies() only ever fires when each wave is complete.
            if (!asteroid.IsRunning() && !turret.IsRunning() && !chaser.IsRunning() && notificationDismissed)
            {
                switch (spawnWave)
                {
                   // W = 3840.0f, H = 2160.0f
                case 0:
                    // Re-initialize the spawners with each wave
                    asteroid = Spawner();
                    turret = Spawner();
                    chaser = Spawner();
                    // Add spawn points
                    asteroid.AddSpawnPoint({ 350, 350 });
                    asteroid.AddSpawnPoint({ 3490, 350 });
                    asteroid.AddSpawnPoint({ 350, 2110 });
                    asteroid.AddSpawnPoint({ 3490, 2110 });
                    turret.AddSpawnPoint({ 150, 1200 });
                    turret.AddSpawnPoint({ 3690, 1200 });
                    chaser.AddSpawnPoint({ 950, 1695 });
                    chaser.AddSpawnPoint({ 2800, 1695 });
                    // Add waves
                    asteroid.AddWave({ {{"Medium Asteroid", 8}}, 0.0f, 0.0f });
                    turret.AddWave({ {{"Turret", 2}}, 0.0f, 0.0f });
                    chaser.AddWave({ {{"Chaser", 2}}, 0.0f, 0.0f });
                    // Start spawners
                    asteroid.Start();
                    turret.Start();
                    chaser.Start();
                    // Increment spawn wave count
                    ++spawnWave;
                    // This allows the pre-wave notification to activate automatially
                    notificationDismissed = false;
                    break;
                case 1:
                    // Re-initialize the spawners with each wave
                    asteroid = Spawner();
                    turret = Spawner();
                    chaser = Spawner();
                    // Add spawn points
                    chaser.AddSpawnPoint({ 1920, 250 });
                    chaser.AddSpawnPoint({ 1920, 1910 });
                    chaser.AddSpawnPoint({ 400, 250 });
                    chaser.AddSpawnPoint({ 400, 1080});
                    chaser.AddSpawnPoint({ 400, 1910});
                    chaser.AddSpawnPoint({ 3440, 250});
                    chaser.AddSpawnPoint({ 3440, 1080 });
                    chaser.AddSpawnPoint({ 3440, 1910 });
                    // Add waves
                    chaser.AddWave({ {{"Chaser", 10}}, 0.0f, 0.0f });
                    // Start spawners
                    chaser.Start();
                    // Increment spawn wave count
                    ++spawnWave;
                    // This allows the pre-wave notification to activate automatially
                    notificationDismissed = false;
                    break;
                case 2:
                    // Re-initialize the spawners with each wave
                    asteroid = Spawner();
                    turret = Spawner();
                    chaser = Spawner();
                    // Add spawn points
                    asteroid.AddSpawnPoint({ 1920, 250 });
                    asteroid.AddSpawnPoint({ 1920, 1910 });
                    asteroid.AddSpawnPoint({ 400, 250 });
                    asteroid.AddSpawnPoint({ 400, 1080 });
                    asteroid.AddSpawnPoint({ 400, 1910 });
                    asteroid.AddSpawnPoint({ 3440, 250 });
                    asteroid.AddSpawnPoint({ 3440, 1080 });
                    asteroid.AddSpawnPoint({ 3440, 1910 });
                    turret.AddSpawnPoint({ 150, 150 });
                    turret.AddSpawnPoint({ 3690, 2010 });
                    // Add waves
                    asteroid.AddWave({ {{"Large Asteroid", 20}}, 0.0f, 0.0f });
                    turret.AddWave({ {{"Turret", 2}}, 0.0f, 0.0f });
                    // Start spawners
                    asteroid.Start();
                    turret.Start();
                    // Increment spawn wave count
                    ++spawnWave;
                    // No need to setup the pre-wave notification on the final wave
                    break;
                default:
                    allWavesFinished = true;
                }
            }
        }

    public:
        ThisScene() = default;
        ~ThisScene() override = default;

        void Init() override {
            //// ANYTHING THAT NEEDS TO BE LOADED OR INITIALIZED AT SCENE START GOES HERE. ////

            // Initialize level
            level.Clear();
            // Set bounds
            const float W = 3840.0f, H = 2160.0f;
            const float border = 40.0f;
            level.SetBounds(border, border, W - border * 2, H - border * 2);
            level.SetSpawn(1920.0f, 1080.0f); // Center screen

            // Build level
            level.Clear();
            level.AddWall(1100, 400, 400, 300);
            level.AddWall(2300, 400, 400, 300);
            level.AddWall(1100, 1600, 1600, 150);
            level.AddWall(950, 1495, 300, 100);
            level.AddWall(2550, 1495, 300, 100);

            // Initialize player
            player.NewGame();
            player.Spawn(level.GetSpawn());
            player.Ship().SetMaxShots(5);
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

            // Spawn enemies
            SpawnEnemies();

            // Update the wait timer
            waitTimer.Update(deltaTime);

            // Consolidate all enemies into one vector for looping later
            enemies.clear();
            for (const auto& enemy : asteroid.Enemies()) { enemies.emplace_back(enemy.get()); }
            for (const auto& enemy : turret.Enemies()) { enemies.emplace_back(enemy.get()); }
            for (const auto& enemy : chaser.Enemies()) { enemies.emplace_back(enemy.get()); }

            // Update the player
            player.Update();
            // Update the spawner
            asteroid.Update(deltaTime);
            turret.Update(deltaTime);
            chaser.Update(deltaTime);
                         
            // Handle game state
            if (state == State::Playing && player.IsAlive() && allWavesFinished) {
                state = State::Victory;
            }

            // If no wave is active, initialize
            if (!asteroid.IsRunning() && !turret.IsRunning() && !chaser.IsRunning()) {
                // Clear projectiles and enemies
                projectiles.Clear();
                asteroid.Clear();
                turret.Clear();
                chaser.Clear();
                // Reset player
                player.Ship().SetVel({ 0.0f, 0.0f });
                player.Ship().SetPos({ 1920.0f, 1080.0f });
                player.Ship().SetAngle({ 0.0f });
                // Start wait timer if it's not already running
                if (!waitTimer.IsRunning())
                {
                    waitTimer.Start();
                }
                // Dismiss pre-wave notification
                if (!notificationDismissed && input.AnyKey()) {
                    if (waitTimer.IsFinished()) {
                        notificationDismissed = true;
                        waitTimer.Stop();
                    }
                }
            }

            // On game over, press any key to restart the entire level
            if (player.IsGameOver() && input.AnyKey()) {
                sceneManager->ChangeScene("SceneLevel2");
            }

            // On victory, press any key to continue to the next level
            if (state == State::Victory && input.AnyKey()) {
                sceneManager->ChangeScene("SceneMainMenu");
            }

            //DEBUG CHEATS
            if (IsKeyPressed(KEY_F7)) {
                PlayerInvincible = !PlayerInvincible;
            }
            if (IsKeyPressed(KEY_F8)) {
                asteroid.Clear();
                turret.Clear();
                chaser.Clear();
            }

            // NOTE: If you want to change scenes, do that here using the following code:
            // sceneManager->ChangeScene("SceneLevel1");
        }

        void FixedUpdate(float fixedDeltaTime) override {
            // Lambda, same as above, but this time using fixedDeltaTime. Lets us use dt(5.0f) instead of 5.0f * fixedDeltaTime.
            auto dt = [fixedDeltaTime](auto val) {
                if constexpr (std::is_same_v<decltype(val), Vector2>) { return Vector2{ val.x * fixedDeltaTime, val.y * fixedDeltaTime }; }
                else { return val * fixedDeltaTime; }
                };

            //// PHYSICS AND COLLISIONS GO HERE. ////
            //// ANY OTHER FRAMERATE-SENSITIVE LOGIC SHOULD GO HERE TOO. IF IN DOUBT, PUT IT IN UPDATE INSTEAD. ////

            // Projectile-to-level collision
            projectiles.FixedUpdate(fixedDeltaTime, level);

            // Enemy movement & enemy-to-player collision
            asteroid.FixedUpdate(fixedDeltaTime, player.Ship(), projectiles);
            turret.FixedUpdate(fixedDeltaTime, player.Ship(), projectiles);
            chaser.FixedUpdate(fixedDeltaTime, player.Ship(), projectiles);

            // Enemy-to-enemy collision
            for (size_t i = 0; i < enemies.size(); ++i)
                for (size_t k = i + 1; k < enemies.size(); ++k)
                    BaseEnemy::CollidePair(*enemies[i], *enemies[k]);

            // Enemy-to-level collision
            for (auto& enemy : enemies) {
                level.AsteroidCollide(*enemy);
            }

            // Projectile-to-enemy collision
            Damage::ResolvePlayerShots(projectiles, asteroid.Enemies());
            Damage::ResolvePlayerShots(projectiles, turret.Enemies());
            Damage::ResolvePlayerShots(projectiles, chaser.Enemies());

            // Update player physics and respawn logic
            if (player.FixedUpdate(fixedDeltaTime, projectiles)) {
                // When the player dies:

                // Reset player spawn.
                player.Spawn(level.GetSpawn());
                // Clear projectiles
                projectiles.Clear();
                // Stop spawner
                asteroid.Stop();
                turret.Stop();
                chaser.Stop();
                // Reset incomplete wave
                --spawnWave;
                
                // Start playing
                state = State::Playing;
            }
            // Player-to-level collision
            if (player.IsAlive()) level.Collide(player.Ship());

            // Handle player state
            if (state == State::Playing && Damage::ShipHitByEnemy(player.Ship(), asteroid.Enemies()) ||
                state == State::Playing && Damage::ShipHitByEnemy(player.Ship(), turret.Enemies()) ||
                state == State::Playing && Damage::ShipHitByEnemy(player.Ship(), chaser.Enemies()) ||
                state == State::Playing && Damage::ShipHitByEnemyProj(player.Ship(), projectiles)) {
                if (!PlayerInvincible) { player.Kill(); }
            }
        }

        void Render() override {
            //// GRAPHICS/RENDERING CODE GOES HERE. ////
            //// ANYTHING THAT DRAWS PIXELS TO THE SCREEN. PRETTY SELF-EXPLANATORY. ////

            level.Draw();
            asteroid.Draw();
            turret.Draw();
            chaser.Draw();
            player.Draw();
            projectiles.Draw();
            player.DrawHUD();

            if (state == State::Victory) {
                const char* msg = "VICTORY!";
                const char* sub = "Press any key to continue";
                DrawRectangle(960, 850, 1920, 400, GREEN);
                DrawRectangle(968, 858, 1904, 384, BLACK);
                DrawText(msg, (3840 - MeasureText(msg, 200)) / 2, 900, 200, GREEN);
                DrawText(sub, (3840 - MeasureText(sub, 80)) / 2, 1150, 80, LIGHTGRAY);
            }

            if (!asteroid.IsRunning() && !turret.IsRunning() && !chaser.IsRunning() && !notificationDismissed) {
                std::string msgStr = "Wave " + std::to_string(spawnWave + 1) + " Start";
                const char* msg = msgStr.c_str();
                std::string subStr = "";
                if (waitTimer.IsRunning() && !waitTimer.IsFinished()) {
                    subStr = "Waiting " + std::format("{:.1f}", waitDuration - (waitTimer.getProgress() * waitDuration)) + " seconds...";
                }
                else if (waitTimer.IsFinished()) {
                    subStr = "Press any key to proceed";
                }
                const char* sub = subStr.c_str();
                DrawRectangle(960, 850, 1920, 400, BLUE);
                DrawRectangle(968, 858, 1904, 384, BLACK);
                DrawText(msg, (3840 - MeasureText(msg, 200)) / 2, 900, 200, BLUE);
                DrawText(sub, (3840 - MeasureText(sub, 80)) / 2, 1150, 80, LIGHTGRAY);
            }
        }

        void DrawDebugUI() override {
            //// ANY DEBUG UI ELEMENTS GO HERE. ////
            //// THIS CAN BE GRAPHICS DRAWN TO THE SCREEN NORMALLY, OR IMGUI PANELS. ////
            //// NOTE THAT ANYTHING IN HERE WILL NOT APPEAR IN RELEASE BUILDS OF THE GAME. ////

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