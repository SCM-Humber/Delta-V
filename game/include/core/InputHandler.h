#pragma once
#include <raylib.h>
#include <vector>

using namespace std;

class InputHandler {
public:
    struct InputAction {
        // these are populated based on which function alias is used
        vector<KeyboardKey> keys;
        vector<GamepadButton> buttons;

        // Check if the button has been pressed and released
        bool Pressed() const {
            for (auto k : keys) {
                if (IsKeyPressed(k)) {return true;}
            }
            for (auto b : buttons) {
                if (IsGamepadButtonPressed(0, b)) {return true;}
            }
            return false;
        }

        // Check if the button is being held
        bool Held() const {
            for (auto k : keys) {
                if (IsKeyDown(k)) {return true;}
            }
            for (auto b : buttons) {
                if (IsGamepadButtonDown(0, b)) {return true;}
            }
            return false;
        }

        // Check if the button has been released
        bool Released() const {
            for (auto k : keys) {
                if (IsKeyReleased(k)) {return true;}
            }
            for (auto b : buttons) {
                if (IsGamepadButtonReleased(0, b)) {return true;}
            }
            return false;
        }
    };

    // Gameplay input aliases
    InputAction FireWeapon;
    InputAction TurnLeft;
    InputAction TurnRight;
    InputAction Accelerate;
    InputAction QuickTurn;

    // Menu input aliases
    InputAction MenuSelect;
    InputAction MenuCancel;
    InputAction MenuLeft;
    InputAction MenuRight;
    InputAction MenuUp;
    InputAction MenuDown;

    // Special input aliases
    InputAction GamePause;

    InputHandler() {
        // Gameplay input buttons
        FireWeapon  = { {KEY_SPACE, KEY_LEFT_CONTROL, KEY_RIGHT_CONTROL},
                         {GAMEPAD_BUTTON_RIGHT_FACE_LEFT, GAMEPAD_BUTTON_RIGHT_FACE_UP, GAMEPAD_BUTTON_LEFT_TRIGGER_2, GAMEPAD_BUTTON_RIGHT_TRIGGER_2} };
        TurnLeft    = { {KEY_A, KEY_LEFT},
                         {GAMEPAD_BUTTON_LEFT_FACE_LEFT} };
        TurnRight   = { {KEY_D, KEY_RIGHT},
                         {GAMEPAD_BUTTON_LEFT_FACE_RIGHT} };
        Accelerate  = { {KEY_W, KEY_UP},
                         {GAMEPAD_BUTTON_LEFT_FACE_UP, GAMEPAD_BUTTON_RIGHT_FACE_DOWN, GAMEPAD_BUTTON_RIGHT_FACE_RIGHT} };
        QuickTurn   = { {KEY_LEFT_SHIFT, KEY_RIGHT_SHIFT},
                         {GAMEPAD_BUTTON_LEFT_TRIGGER_1, GAMEPAD_BUTTON_RIGHT_TRIGGER_1} };

        // Menu input buttons
        MenuSelect  = { {KEY_ENTER, KEY_SPACE},
                         {GAMEPAD_BUTTON_RIGHT_FACE_DOWN} };
        MenuCancel  = { {KEY_BACKSPACE},
                         {GAMEPAD_BUTTON_RIGHT_FACE_RIGHT} };
        MenuLeft    = { {KEY_LEFT, KEY_A},
                         {GAMEPAD_BUTTON_LEFT_FACE_LEFT} };
        MenuRight   = { {KEY_RIGHT, KEY_D},
                         {GAMEPAD_BUTTON_LEFT_FACE_RIGHT} };
        MenuUp      = { {KEY_UP, KEY_W},
                         {GAMEPAD_BUTTON_LEFT_FACE_UP} };
        MenuDown    = { {KEY_DOWN, KEY_S},
                         {GAMEPAD_BUTTON_LEFT_FACE_DOWN} };

        // Special input buttons
        GamePause   = { {KEY_ESCAPE},
                         {GAMEPAD_BUTTON_MIDDLE_RIGHT} };
    }

    bool AnyKey() { // "Any key? Where's the 'any' key?"
        // Keyboard
        int key = GetKeyPressed();
        while (key != KEY_NULL) {
            if (key != KEY_ESCAPE) {
                return true;
            }
            key = GetKeyPressed();
        }

        // Gamepad
        if ( IsGamepadAvailable(0) ) {
            for (int btn = GAMEPAD_BUTTON_LEFT_FACE_UP; btn <= GAMEPAD_BUTTON_RIGHT_THUMB; ++btn) {
                if (IsGamepadButtonPressed(0, btn) && btn != GAMEPAD_BUTTON_MIDDLE_RIGHT) {
                    return true;
                }
            }
        }

        return false;
    }
};
