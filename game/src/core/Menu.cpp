#include <core/Menu.h>

void Menu::AddMenuItem(MenuItem item) {
    MenuItems.push_back(std::move(item));

    // Ensure height always rounds to a number evenly divisble by the number of menu items.
    int numItems = static_cast<int>(MenuItems.size());
    height = ((baseHeight + numItems - 1) / numItems) * numItems;
}

// These are for changing selectedIndex and executing menu functions.
void Menu::MoveUp() {
    if (selectedIndex == 0)
    { selectedIndex = static_cast<int>(MenuItems.size()); }
    else
    { selectedIndex--; }
}
void Menu::MoveDown() {
    if (selectedIndex == static_cast<int>(MenuItems.size()))
    { selectedIndex = 0; }
    else
    { selectedIndex++; }
}
void Menu::Select() {
    MenuItems[selectedIndex].action();
}