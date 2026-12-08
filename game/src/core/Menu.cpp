#include <core/Menu.h>
#include <raylib.h>

void Menu::Init() {
    sounds.addSounds({SoundManager::Sounds::MenuMove, SoundManager::Sounds::MenuSelect});
    sounds.loadSounds();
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
}

// These are for changing selectedIndex and executing menu functions.
void Menu::MoveUp() {
    if (selectedIndex == 0)
    { selectedIndex = static_cast<int>(MenuItems.size()) - 1; }
    else
    { selectedIndex--; }
    sounds.playSound(SoundManager::Sounds::MenuMove);
}
void Menu::MoveDown() {
    if (selectedIndex == static_cast<int>(MenuItems.size()) - 1)
    { selectedIndex = 0; }
    else
    { selectedIndex++; }
    sounds.playSound(SoundManager::Sounds::MenuMove);
}
void Menu::Select() {
    MenuItems[selectedIndex].action();
    sounds.playSound(SoundManager::Sounds::MenuSelect);
}

void Menu::Update(double deltaTime) {

}

void Menu::Render() {
    DrawRectangleGradientH(posX - mItemWidth[selectedIndex] / 2 - 250, posY + mItemCenter[selectedIndex] - height / MenuItems.size() / 3, 250, height / MenuItems.size(), BLANK, DARKGRAY);
    DrawRectangleV({ static_cast<float>(posX - mItemWidth[selectedIndex] / 2), static_cast<float>(posY + mItemCenter[selectedIndex] - (height / MenuItems.size() / 3)) }, { static_cast<float>(mItemWidth[selectedIndex]), static_cast<float>(height) / static_cast<float>(MenuItems.size()) }, DARKGRAY);
    DrawRectangleGradientH(posX + mItemWidth[selectedIndex] / 2, posY + mItemCenter[selectedIndex] - height / MenuItems.size() / 3, 250, height / MenuItems.size(), DARKGRAY, BLANK);
    for (size_t count = 0; const auto& item : MenuItems) {
        DrawText(item.label.c_str(), posX - (mItemWidth[count] / 2), posY + mItemCenter[count], fontSize, LIGHTGRAY);
        count++;
    }
}