#include "level/Level.h"
#include "entities/PlayerShip.h"

void Level::Clear() {
    walls.clear();
}

void Level::SetBounds(float x, float y, float w, float h) {
    bounds = { x, y, w, h };
}

void Level::SetSpawn(float x, float y) {
    spawn = { x, y };
}

void Level::AddWall(float x, float y, float w, float h) {
    walls.push_back({ x, y, w, h });
}

void Level::Collide(PlayerShip& ship) const {
    ship.BounceBounds(bounds);
    for (const Rectangle& wall : walls) {
        ship.BounceOff(wall);
    }
}

bool Level::ObstructsShot(Vector2 c, float r) const { //Projectile collision using raylib function
    if (!CheckCollisionPointRec(c, bounds)) return true;   // left the arena
    for (const Rectangle& w : walls)
        if (CheckCollisionCircleRec(c, r, w)) return true;
    return false;
}

void Level::Draw() const {
    DrawRectangleLinesEx(bounds, 4.0f, DARKBLUE);
    for (const Rectangle& wall : walls) {
        DrawRectangleLinesEx(wall, 3.0f, RED);
    }
}
