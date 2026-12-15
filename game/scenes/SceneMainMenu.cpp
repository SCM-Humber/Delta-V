#include "core/Scene.h"
#include "core/SceneManager.h"
#include "core/DisplayManager.h"
#include "core/InputHandler.h"
#include "core/SoundManager.h"
#include "core/Timer.h"
#include "core/Ease.h"
#include <raylib.h>
#include <core/Menu.h>
#include <imgui.h>

namespace { // Wrap the class in an anonymous namespace so we can re-use a generic class name and avoid errors.

    class ThisScene : public Scene {
    private:
        Menu mainMenu = Menu(1920,1280,450,80);
        Image imgLoad = {};
        Texture2D logo = {};
        Texture2D logo_left = {};
        Texture2D logo_right = {};
        Texture2D logo_mask = {};

        InputHandler input;
        SoundManager sounds;

        Menu levelsMenu = Menu(1920, 1280, 600, 80);

        bool levelSelect = false;

        // Timers
        Timer animTimer = Timer(1.0f);
        int animStage = 0;

    public:
        ThisScene() {
            // No pausing in the main menu
            pausable = false;
        }
        ~ThisScene() override = default;

        void Init() override {
            //// ANYTHING THAT NEEDS TO BE LOADED OR INITIALIZED AT SCENE START GOES HERE. ////
            
            // Main menu initialization
            mainMenu.Init();
            mainMenu.AddMenuItem({
                .label = "Start Game",
                .action = [this]() {
                    sceneManager->ChangeScene("SceneLevel1Alt");
                }
            });
            mainMenu.AddMenuItem({
                .label = "Level Select",
                .action = [this]() {
                    levelSelect = true;
                }
            });
            mainMenu.AddMenuItem({
                .label = "Quit",
                .action = [this]() {
                    sceneManager->QuitGame();
                }
            });

            // MLevel select menu initialization
            levelsMenu.Init();
            levelsMenu.AddMenuItem({
                .label = "Level 1",
                .action = [this]() {
                    sceneManager->ChangeScene("SceneLevel1Alt");
                }
                });
            levelsMenu.AddMenuItem({
                .label = "Level 2",
                .action = [this]() {
                    sceneManager->ChangeScene("SceneLevel3");
                }
                });
            levelsMenu.AddMenuItem({
                .label = "Level 3",
                .action = [this]() {
                    sceneManager->ChangeScene("SceneLevel2");
                }
                });
            levelsMenu.AddMenuItem({
                .label = "Back",
                .action = [this]() {
                    levelSelect = false;
                }
                });

            // Load logo images
            imgLoad = LoadImage("game/assets/logo.png");
            logo = LoadTextureFromImage(imgLoad);
            UnloadImage(imgLoad);
            imgLoad = LoadImage("game/assets/logo_left.png");
            logo_left = LoadTextureFromImage(imgLoad);
            UnloadImage(imgLoad);
            imgLoad = LoadImage("game/assets/logo_right.png");
            logo_right = LoadTextureFromImage(imgLoad);
            UnloadImage(imgLoad);
            imgLoad = LoadImage("game/assets/logo_mask.png");
            logo_mask = LoadTextureFromImage(imgLoad);
            UnloadImage(imgLoad);

            animTimer.Start();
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

            animTimer.Update(deltaTime);

            // Don't update the menus until the intro animation is finished.
            if (animStage >= 2)
            {
                mainMenu.Update(deltaTime);
                levelsMenu.Update(deltaTime);
            }

            //// REGULAR GAME LOGIC UPDATES GO HERE. ////
            //// IF YOU'RE NOT SURE WHERE TO PUT SOMETHING, PUT IT HERE. IT CAN BE MOVED LATER IF NEEDED. ////
            if (input.MenuUp.Pressed()) {
                if (levelSelect) { levelsMenu.MoveUp(); }
                else { mainMenu.MoveUp(); }
            }
            if (input.MenuDown.Pressed()) {
                if (levelSelect) { levelsMenu.MoveDown(); }
                else { mainMenu.MoveDown(); }
            }
            if (input.MenuSelect.Pressed() && animStage >= 2) {
                if (levelSelect) { levelsMenu.Select(); }
                else { mainMenu.Select(); }
            }
            if (input.MenuCancel.Pressed()) {
                if (levelSelect) { levelSelect = false; }
            }

            // Animation timeline
            switch (animStage) {
            case 0: // Logo slides up and fades in.
                if (animTimer.IsFinished()) {
                    animTimer.Reset();
                    ++animStage;
                }
                break;
            case 1: // Logo halves slide apart.
                if (animTimer.IsFinished()) {
                    animTimer.Reset();
                    ++animStage;
                }
                break;
            case 2: // Screen flashes.
                if (animTimer.IsFinished()) {
                    animTimer.Reset();
                    ++animStage;
                }
                break;
            default:
                animTimer.Stop();
                break;
            }

            if (animStage < 2 && input.AnyKey())
            {
                animStage = 2;
                animTimer.Reset();
            }

            // NOTE: If you want to change scenes, do that here using the following code:
            // sceneManager->ChangeScene("SceneName");
        }

        void FixedUpdate(float fixedDeltaTime) override {
            // Lambda, same as above, but this time using fixedDeltaTime. Lets us use dt(5.0f) instead of 5.0f * fixedDeltaTime.
            auto dt = [fixedDeltaTime](auto val) {
                if constexpr (std::is_same_v<decltype(val), Vector2>) { return Vector2{ val.x * fixedDeltaTime, val.y * fixedDeltaTime }; }
                else { return val * fixedDeltaTime; }
            };

            //// PHYSICS AND COLLISIONS GO HERE. ////
            //// ANY OTHER FRAMERATE-SENSITIVE LOGIC SHOULD GO HERE TOO. IF IN DOUBT, PUT IT IN UPDATE INSTEAD. ////


        }

        void Render() override {
            //// GRAPHICS/RENDERING CODE GOES HERE. ////
            //// ANYTHING THAT DRAWS PIXELS TO THE SCREEN. PRETTY SELF-EXPLANATORY. ////

            // Animated intro
            switch (animStage) {
            case 0:
                DrawTexture(logo_right, 700, std::lerp(881, 581, Ease::In(animTimer.getProgress())), WHITE);
                DrawTexture(logo_mask, 1240, std::lerp(840, 540, Ease::In(animTimer.getProgress())), WHITE);
                DrawRectangle(700, 540, 600, std::lerp(800, 500, Ease::In(animTimer.getProgress())), BLACK);
                DrawTexture(logo_left, 1330, std::lerp(892, 592, Ease::In(animTimer.getProgress())), WHITE);
                DrawRectangle(960, 540, 1920, 1080, Fade(BLACK, 1.0f - Ease::In(animTimer.getProgress())));
                break;
            case 1:
                DrawTexture(logo_right, std::lerp(700, 1590, Ease::InOut(animTimer.getProgress())), 581, WHITE);
                DrawTexture(logo_mask, std::lerp(1240, 590, Ease::InOut(animTimer.getProgress())), 540, WHITE);
                DrawRectangle(700, 540, 600, 500, BLACK);
                DrawTexture(logo_left, std::lerp(1330, 680, Ease::InOut(animTimer.getProgress())), 592, WHITE);
                break;
            case 2:
                DrawTexture(logo, 1920 - (logo.width / 2), 500, WHITE);
                mainMenu.Render();
                DrawRectangle(0, 0, 3840, 2160, Fade(WHITE, 1.0f - Ease::In(animTimer.getProgress())));
                break;
            default:
                DrawTexture(logo, 1920 - (logo.width / 2), 500, WHITE);
                mainMenu.Render();
                break;
            }

            if (levelSelect) {
                DrawRectangle(1420, 1080, 1000, 800, WHITE);
                DrawRectangle(1428, 1088, 984, 784, BLACK);
                DrawText("SELECT A LEVEL", (3840 - MeasureText("SELECT A LEVEL", 100)) / 2, 1130, 100, WHITE);

                levelsMenu.Render();
            }
        }

        void DrawDebugUI() override {
            //// ANY DEBUG UI ELEMENTS GO HERE. ////
            //// THIS CAN BE GRAPHICS DRAWN TO THE SCREEN NORMALLY, OR IMGUI PANELS. ////
            //// NOTE THAT ANYTHING IN HERE WILL NOT APPEAR IN RELEASE BUILDS OF THE GAME. ////

        }

        void Unload() override {
            //// IF YOU EXPLICITLY LOAD ANYTHING ANYWHERE, MAKE SURE TO UNLOAD IT HERE. ////
            UnloadTexture(logo);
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