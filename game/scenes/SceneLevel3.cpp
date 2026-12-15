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
#include <format>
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

        // Initialize Timers
        Timer wallCycle1 = Timer(8.0f);
        Timer wallCycle2 = Timer(8.0f);
        bool timerFlip = false;

        // Initialize alpha for wall lerping
        float alpha1 = 0.0f, alpha2 = 0.0f;

        //To make mixed-enemy waves.
        size_t spawnWave = 0;
        bool allWavesFinished = false;
        bool notificationDismissed = false;

        // Debug flags
        bool PlayerInvincible = false;

        void SpawnEnemies() {
            // This should ensure that SpawnEnemies() only ever fires when each wave is complete.
            if (!asteroid.IsRunning() && !turret.IsRunning() && !chaser.IsRunning())
            {
                switch (spawnWave)
                {
                case 0:
                    // Re-initialize the spawners with each wave
                    asteroid = Spawner();
                    turret = Spawner();
                    chaser = Spawner();
                    // Add spawn points
                    
                    // Add waves
                    
                    // Start spawners
                    asteroid.Start();
                    turret.Start();
                    chaser.Start();
                    // Increment spawn wave count
                    ++spawnWave;
                    // This allows the pre-wave notification to activate automatially
                    notificationDismissed = false;
                    // Start the wall cycle timer
                    wallCycle1.Start();
                    break;
                case 1:
                    // Re-initialize the spawners with each wave
                    asteroid = Spawner();
                    turret = Spawner();
                    chaser = Spawner();
                    // Add spawn points
                   
                    // Add waves
                    
                    // Start spawners
                    turret.Start();
                    chaser.Start();
                    // Increment spawn wave count
                    ++spawnWave;
                    // This allows the pre-wave notification to activate automatially
                    notificationDismissed = false;
                    // Start the wall cycle timer
                    wallCycle1.Start();
                    break;
                case 2:
                    // Re-initialize the spawners with each wave
                    asteroid = Spawner();
                    turret = Spawner();
                    chaser = Spawner();
                    // Add spawn points
                    
                    // Add waves
                    
                    // Start spawners
                    asteroid.Start();
                    // Increment spawn wave count
                    ++spawnWave;
                    // No need to setup the pre-wave notification on the final wave
                    // Start the wall cycle timer
                    wallCycle1.Start();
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

            // Initialize player
            player.NewGame();
            player.Spawn(level.GetSpawn());
            player.Ship().SetMaxShots(100);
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

            // Consolidate all enemies into one vector for looping later
            enemies.clear();
            for (const auto& enemy : asteroid.Enemies()) { enemies.emplace_back(enemy.get()); }
            for (const auto& enemy : turret.Enemies()) { enemies.emplace_back(enemy.get()); }
            for (const auto& enemy : chaser.Enemies()) { enemies.emplace_back(enemy.get()); }

            // Update the wait timer
            waitTimer.Update(deltaTime);
            
            // Update the wall cycle timers.
            wallCycle1.Update(deltaTime);
            wallCycle2.Update(deltaTime);

            // Because I'm using custom easing functions for wall movement, I'm rebuilding the walls
            // here every frame instead of using level.AddMovingWall() and level.FixedUpdate(dt).

            // Derive eased alpha from timers
            if (timerFlip)
            {
                alpha1 = 1.0f - Ease::InOut(wallCycle2.getProgress());
                alpha2 = 1.0f - Ease::InOut(wallCycle1.getProgress());
            }
            else
            {
                alpha1 = Ease::InOut(wallCycle1.getProgress());
                alpha2 = Ease::InOut(wallCycle2.getProgress());
            }

            // Build level
            level.Clear();
            // Because timer update already takes in deltaTime, we don't need to apply dt to alpha while lerping.
            level.AddWall(std::lerp(480.0f, 2880.0f, alpha1), std::lerp(360.0f, 1440.0f, alpha2), 480.0f, 360.0f);
            level.AddWall(std::lerp(2880.0f, 480.0f, alpha2), std::lerp(360.0f, 1440.0f, alpha1), 480.0f, 360.0f);
            level.AddWall(std::lerp(2880.0f, 480.0f, alpha1), std::lerp(1440.0f, 360.0f, alpha2), 480.0f, 360.0f);
            level.AddWall(std::lerp(480.0f, 2880.0f, alpha2), std::lerp(1440.0f, 360.0f, alpha1), 480.0f, 360.0f);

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
                // Reset moving walls
                wallCycle1.Stop();
                wallCycle2.Stop();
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
                sceneManager->ChangeScene("SceneLevel3");
            }

            // On victory, press any key to continue to the next level
            if (state == State::Victory && input.AnyKey()) {
                sceneManager->ChangeScene("SceneMainMenu");
            }

            // Alternate the cycle timers
            // Do this last so it doesn't clip the last timer update.
            if (wallCycle1.IsFinished())
            {
                wallCycle1.Stop();
                wallCycle2.Reset();
                wallCycle2.Start();
                timerFlip = true;
            }
            if (wallCycle2.IsFinished())
            {
                wallCycle2.Stop();
                wallCycle1.Reset();
                wallCycle1.Start();
                timerFlip = false;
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
                // Reset walls
                wallCycle1.Reset();
                wallCycle2.Stop();
                timerFlip = false;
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
                player.Kill();
            }
        }

        void Render() override {
            //// GRAPHICS/RENDERING CODE GOES HERE. ////
            //// ANYTHING THAT DRAWS PIXELS TO THE SCREEN. PRETTY SELF-EXPLANATORY. ////

            level.Draw();
            player.Draw();
            asteroid.Draw();
            turret.Draw();
            chaser.Draw();
            projectiles.Draw();
            player.DrawHUD();

            if (state == State::Victory) {
                const char* msg = "VICTORY!";
                const char* sub = "Press any key to continue";
                DrawRectangle(960, 850, 1920, 400, BLACK);
                DrawRectangleLines(960, 850, 1920, 400, YELLOW);

                DrawText(msg, (3840 - MeasureText(msg, 200)) / 2, 900, 200, GREEN);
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