#include <core/Menu.h>
#include <raylib.h>

void Menu::Init() {
    sounds.unloadSounds();
    sounds.addSounds({SoundManager::Sounds::MenuMove, SoundManager::Sounds::MenuSelect});
    sounds.loadSounds();
    cursorTimer.Start();

    selectedIndex = 0;

    // Snap cursor immediately to the initial selection without sliding in from (0,0)
    if (!MenuItems.empty()) {
        cursorCurrentPos = cursorStartPos = cursorTargetPos = GetTargetCursorPos(selectedIndex);
    }
}

void Menu::AddMenuItem(MenuItem item) {
    MenuItems.push_back(std::move(item));

    // Ensure height always rounds to a number evenly divisble by the number of menu items.
    int numItems = static_cast<int>(MenuItems.size());
    height =((baseHeight + numItems - 1) / numItems) * numItems;

    mItemCenter.clear();
    mItemWidth.clear();

    for (size_t count = 0; const auto& item : MenuItems) {
        int displayWidth = MeasureText(item.label.c_str(), fontSize);
        mItemWidth.push_back(displayWidth);
        int displayHeight = height / numItems;
        mItemCenter.push_back(displayHeight * count);
        count++;
    }

    // Keep cursor synced if items are added after Init()
    if (!MenuItems.empty()) {
        cursorCurrentPos = cursorStartPos = cursorTargetPos = GetTargetCursorPos(selectedIndex);
    }
}

// These are for changing selectedIndex and executing menu functions.
void Menu::MoveUp() {
    if (MenuItems.empty()) return;

    if (selectedIndex == 0)
    { selectedIndex = static_cast<int>(MenuItems.size()) - 1; }
    else
    { selectedIndex--; }

    StartCursorMove();
    sounds.playSound(SoundManager::Sounds::MenuMove);
}
void Menu::MoveDown() {
    if (MenuItems.empty()) return;

    if (selectedIndex == static_cast<int>(MenuItems.size()) - 1)
    { selectedIndex = 0; }
    else
    { selectedIndex++; }
    StartCursorMove();
    sounds.playSound(SoundManager::Sounds::MenuMove);
}
void Menu::Select() {
    if (MenuItems.empty()) return;

    MenuItems[selectedIndex].action();
    sounds.playSound(SoundManager::Sounds::MenuSelect);
}

Vector2 Menu::GetTargetCursorPos(int index) const {
    if (MenuItems.empty() || index < 0 || index >= static_cast<int>(MenuItems.size())) {
        return { static_cast<float>(posX), static_cast<float>(posY) };
    }

    float radius = GetCursorRadius();
    float padding = radius * 1.5f; // Gap between chevron tip and text's left edge

    float textLeftEdge = static_cast<float>(posX) - (mItemWidth[index] * 0.5f);
    float targetX = textLeftEdge - radius - padding;
    float targetY = static_cast<float>(posY + mItemCenter[index]) + (fontSize * 0.5f);

    return { targetX, targetY };
}

void Menu::StartCursorMove() {
    // Capture current mid-flight position so rapid inputs redirect seamlessly
    cursorStartPos = cursorCurrentPos;
    cursorTargetPos = GetTargetCursorPos(selectedIndex);
    moveTimer.Reset();
    moveTimer.Start();
}

void Menu::DrawCursor(Vector2 pos, float radius) {
    float phase = cursorTimer.getProgress(); // 0.0f -> 1.0f

    // 0.0 (squished at start) -> 1.0 (full height at midpoint 0.5) -> 0.0 (squished at end)
    float heightFactor = 1.0f - std::fabs(2.0f * phase - 1.0f);

    // Minimum half-height is 2.0f (4px total height) up to full half-height (radius * 0.7f)
    float fullHalfHeight = radius * 0.7f;
    float currentHalfHeight = std::lerp(2.0f, fullHalfHeight, heightFactor);
    float scaleY = currentHalfHeight / fullHalfHeight;

    // Color shading for faux-3D spin
    Color frontColor = BLUE;
    if (phase < 0.5f) {
        // Expanding: SKYBLUE -> BLUE
        float t = phase / 0.5f;
        frontColor = ColorLerp(SKYBLUE, BLUE, t);
    }
    else if (phase < 0.75f) {
        // Squishing (first half): BLUE -> DARKBLUE
        float t = (phase - 0.5f) / 0.25f;
        frontColor = ColorLerp(BLUE, DARKBLUE, t);
    }
    else {
        // Squishing (second half): DARKBLUE -> BLACK
        float t = (phase - 0.75f) / 0.25f;
        frontColor = ColorLerp(DARKBLUE, BLACK, t);
    }

    auto drawChevron = [&](float inset, Color col) {
        float r = std::max(1.0f, radius - inset);
        float halfH = std::max(1.0f, (radius * 0.7f - inset) * scaleY);

        Vector2 nose = { pos.x + r,         pos.y };
        Vector2 top = { pos.x - r * 0.7f,  pos.y - halfH };
        Vector2 notch = { pos.x - r * 0.35f, pos.y };
        Vector2 bottom = { pos.x - r * 0.7f,  pos.y + halfH };

        DrawTriangle(nose, top, notch, col);
        DrawTriangle(nose, notch, bottom, col);
    };

    drawChevron(0.0f, BLUE);
    drawChevron(12.0f, frontColor);
}

void Menu::Update(float deltaTime) {
    // Loop the faux-3D spin animation
    cursorTimer.Update(deltaTime);
    if (cursorTimer.IsFinished()) {
        cursorTimer.Reset();
        cursorTimer.Start();
    }

    // Interpolate cursor position smoothly when changing menu items
    if (moveTimer.IsRunning()) {
        moveTimer.Update(deltaTime);
        float t = Ease::Out(moveTimer.getProgress());
        cursorCurrentPos.x = std::lerp(cursorStartPos.x, cursorTargetPos.x, t);
        cursorCurrentPos.y = std::lerp(cursorStartPos.y, cursorTargetPos.y, t);

        if (moveTimer.IsFinished()) {
            cursorCurrentPos = cursorTargetPos;
            moveTimer.Stop();
        }
    }
}

void Menu::Render() {
    if (MenuItems.empty()) return;

    for (size_t count = 0; const auto& item : MenuItems) {
        Color textColor = (static_cast<int>(count) == selectedIndex) ? WHITE : LIGHTGRAY;
        DrawText(item.label.c_str(), posX - (mItemWidth[count] / 2), posY + mItemCenter[count], fontSize, textColor);
        count++;
    }

    DrawCursor(cursorCurrentPos, GetCursorRadius());
}