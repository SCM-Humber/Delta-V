#include "level/Level.h"
#include "entities/PlayerShip.h"
#include "core/BaseEnemy.h"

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

void Level::AsteroidCollide(BaseEnemy& a) const {
    a.BounceBounds(bounds);
    for (const Rectangle& wall : walls) {
        a.BounceOff(wall);
    }
}

void Level::Draw() const {
    DrawRectangleLinesEx(bounds, 4.0f, DARKBLUE);
    for (const Rectangle& wall : walls) {
        DrawRectangleLinesEx(wall, 3.0f, RED);
    }
}
