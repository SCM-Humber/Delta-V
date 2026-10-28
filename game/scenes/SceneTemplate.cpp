#include "core/Scene.h"
#include "core/SceneManager.h"
#include "core/DisplayManager.h"
#include <raylib.h>
#include <imgui.h>

namespace { // Wrap the class in an anonymous namespace so we can re-use a generic class name and avoid errors.

    class ThisScene : public Scene {
    private:
        Vector2 playerPos = { 0.0, 0.0 };
        float playerSpeed = 600.0f;
        Color playerColor = RED;

        bool showInstructions = false;

    public:
        ThisScene() = default;
        ~ThisScene() override = default;

        void Init() override {
            //// ANYTHING THAT NEEDS TO BE LOADED OR INITIALIZED AT SCENE START GOES HERE. ////

            playerPos = { 3840.0f / 2.0f, 2160.0f / 2.0f };
            playerSpeed = 800.0f; // Pixels per second
            playerColor = RED;
            showInstructions = true;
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

            if (IsKeyPressed(KEY_SPACE)) {
                // Example: Swap to a new instance of this same scene to test the fade transition
                sceneManager->ChangeScene("TestScene");
            }

            if (IsKeyPressed(KEY_H)) {
                showInstructions = !showInstructions;
            }
        }

        void FixedUpdate(float fixedDeltaTime) override {
            // Lambda, same as above, but this time using fixedDeltaTime. Lets us use dt(5.0f) instead of 5.0f * fixedDeltaTime.
            auto dt = [fixedDeltaTime](auto val) {
                if constexpr (std::is_same_v<decltype(val), Vector2>) { return Vector2{ val.x * deltaTime, val.y * deltaTime }; }
                else { return val * deltaTime; }
            };

            //// PHYSICS AND COLLISIONS GO HERE. ////
            //// ANY OTHER FRAMERATE-SENSITIVE LOGIC SHOULD GO HERE TOO. IF IN DOUBT, PUT IT IN UPDATE INSTEAD. ////

            // Continuous movement using fixed time step prevents clipping through walls
            // if the framerate suddenly drops to 10 FPS.
            if (IsKeyDown(KEY_W) || IsKeyDown(KEY_UP))    playerPos.y -= playerSpeed * fixedDeltaTime;
            if (IsKeyDown(KEY_S) || IsKeyDown(KEY_DOWN))  playerPos.y += playerSpeed * fixedDeltaTime;
            if (IsKeyDown(KEY_A) || IsKeyDown(KEY_LEFT))  playerPos.x -= playerSpeed * fixedDeltaTime;
            if (IsKeyDown(KEY_D) || IsKeyDown(KEY_RIGHT)) playerPos.x += playerSpeed * fixedDeltaTime;

            // Basic bounds checking against our virtual resolution
            if (playerPos.x < 100) playerPos.x = 100;
            if (playerPos.x > 3840 - 100) playerPos.x = 3840 - 100;
            if (playerPos.y < 100) playerPos.y = 100;
            if (playerPos.y > 2160 - 100) playerPos.y = 2160 - 100;
        }

        void Render() override {
            //// GRAPHICS/RENDERING CODE GOES HERE. ////
            //// ANYTHING THAT DRAWS PIXELS TO THE SCREEN. PRETTY SELF-EXPLANATORY. ////

            // Draw the background
            DrawRectangleV({ 0, 0 }, { 3840, 2160 }, DARKGRAY);

            // Draw the player
            DrawRectangleV({ playerPos.x - 100, playerPos.y - 100 }, { 200, 200 }, playerColor);

            if (showInstructions) {
                // These coordinates are relative to the virtual space
                DrawText("Use WASD to move", 100, 100, 80, LIGHTGRAY);
                DrawText("Press SPACE to test scene transition", 100, 200, 80, LIGHTGRAY);
                DrawText("Press H to hide these instructions", 100, 300, 80, LIGHTGRAY);
            }
        }

        void DrawDebugUI() override {
            //// ANY DEBUG UI ELEMENTS GO HERE. ////
            //// THIS CAN BE GRAPHICS DRAWN TO THE SCREEN NORMALLY, OR IMGUI PANELS. ////
            //// NOTE THAT ANYTHING IN HERE WILL NOT APPEAR IN RELEASE BUILDS OF THE GAME. ////

            // Create a debug panel specific to this scene
            ImGui::Begin("Test Scene Debug");

            // Display some read-only data
            ImGui::Text("Player X: %.1f", playerPos.x);
            ImGui::Text("Player Y: %.1f", playerPos.y);

            ImGui::Separator();

            // Create interactive sliders that directly modify scene variables
            ImGui::SliderFloat("Speed", &playerSpeed, 100.0f, 1600.0f);

            // ImGui colors are 0.0f to 1.0f floats, Raylib uses 0 to 255 bytes.
            // We convert them to allow ImGui's color picker to alter the Raylib Color.
            float col[3] = { playerColor.r / 255.0f, playerColor.g / 255.0f, playerColor.b / 255.0f };
            if (ImGui::ColorEdit3("Player Color", col)) {
                playerColor.r = (unsigned char)(col[0] * 255.0f);
                playerColor.g = (unsigned char)(col[1] * 255.0f);
                playerColor.b = (unsigned char)(col[2] * 255.0f);
            }

            ImGui::Checkbox("Show Instructions", &showInstructions);

            ImGui::End();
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