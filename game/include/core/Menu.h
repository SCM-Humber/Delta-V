#pragma once
#include <vector>
#include <string>
#include <functional>
#include <core/SoundManager.h>
#include <core/Timer.h>
#include <core/Ease.h>

using namespace std;

class Menu {
private:
    int posX = 0;
    int posY = 0;
    int height = 0;
    int baseHeight = 0;

    int fontSize = 80;

    vector<int> mItemCenter;
    vector<int> mItemWidth;

    // For now I'm not using this, I'm just going to do all the math assuming a center-anchored menu.
    // Still leaving it here so I can easily add a switch for additional anchoring math in the future if I want to.
    // enum anchor {TOP_LEFT, TOP_CENTER, TOP_RIGHT, CENTER_LEFT, CENTER, CENTER_RIGHT, BOTTOM_LEFT, BOTTOM_CENTER, BOTTOM_RIGHT};
    // enum anchor anchorPos = CENTER;

    struct MenuItem {
        string label;
        function<void()> action;
    };

    vector<MenuItem> MenuItems;

    int selectedIndex = 0;

    SoundManager sounds;

    // Cursor animation timer
    Timer cursorTimer = Timer(1.0f);

    // Smooth movement state
    Timer moveTimer = Timer(0.18f);
    Vector2 cursorCurrentPos = { 0.0f, 0.0f };
    Vector2 cursorStartPos = { 0.0f, 0.0f };
    Vector2 cursorTargetPos = { 0.0f, 0.0f };

    float GetCursorRadius() const { return fontSize * 0.65f; }
    Vector2 GetTargetCursorPos(int index) const;
    void StartCursorMove();

public:
    Menu() = default;
    // Menu(int x, int y, int w, int h, anchor a) : posX(x), posY(y), width(w), height(h), baseHeight(h), anchorPos(a) {}
    Menu(int x, int y, int h, int f) : posX(x), posY(y), height(h), baseHeight(h), fontSize(f) {}
    ~Menu() { sounds.unloadSounds(); }

    void Init();

    void AddMenuItem(MenuItem item);

    void MoveUp();
    void MoveDown();
    void Select();

    void DrawCursor(Vector2 pos, float radius);

    void Update(float deltaTime);
    void Render();
    
};