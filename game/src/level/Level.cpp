#include "level/Level.h"
#include "entities/PlayerShip.h"
#include <raymath.h>

void Level::Clear() {
    walls.clear();
    movingWalls.clear();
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

void Level::AddMovingWall(float x, float y, float w, float h, float toX, float toY, float speed) {
    MovingWall mw;
    mw.rect = Rectangle{ x, y, w, h };
    mw.from = { x, y };
    mw.to = { toX, toY };
    mw.speed = speed;
    movingWalls.push_back(mw);
}

void Level::FixedUpdate(float dt) {
    for (MovingWall& mw : movingWalls) {
        float dist = Vector2Distance(mw.from, mw.to);
        if (dist <= 0.0f) continue;

        mw.t += mw.dir * (mw.speed / dist) * dt;
        if (mw.t >= 1.0f) { mw.t = 1.0f; mw.dir = -1; }
        else if (mw.t <= 0.0f) { mw.t = 0.0f; mw.dir = 1; }

        mw.rect.x = Lerp(mw.from.x, mw.to.x, mw.t);
        mw.rect.y = Lerp(mw.from.y, mw.to.y, mw.t);
    }
}

void Level::Collide(PlayerShip& ship) const {
    ship.BounceBounds(bounds);
    for (const Rectangle& wall : walls) {
        ship.BounceOff(wall);
    }
    for (const MovingWall& mw : movingWalls) {
        ship.BounceOff(mw.rect);
    }
}

void Level::AsteroidCollide(BaseEnemy& a) const {
    a.BounceBounds(bounds);
    for (const Rectangle& wall : walls) {
        a.BounceOff(wall);
    }
    for (const MovingWall& mw : movingWalls) {
        a.BounceOff(mw.rect);
    }
}

bool Level::ObstructsShot(Vector2 c, float r) const { //Projectile collision using raylib function
    if (!CheckCollisionPointRec(c, bounds)) return true;   // left the arena
    for (const Rectangle& w : walls)
        if (CheckCollisionCircleRec(c, r, w)) return true;
    for (const MovingWall& mw : movingWalls)
        if (CheckCollisionCircleRec(c, r, mw.rect)) return true;
    return false;
}

void Level::Draw() const {
    float boundsThickness = std::max(bounds.x, bounds.y) * 2.0f;
    DrawRectangleLinesEx({bounds.x - boundsThickness, bounds.y - boundsThickness, bounds.width + boundsThickness * 2.0f, bounds.height + boundsThickness * 2.0f }, boundsThickness, ColorLerp(VIOLET, BLACK, 0.5f));
    DrawRectangleLinesEx({ bounds.x - 8.0f, bounds.y - 8.0f, bounds.width + 16.0f, bounds.height + 16.0f }, 8.0f, VIOLET);
    for (const Rectangle& wall : walls) {
        DrawRectangleRec(wall, YELLOW);
        DrawRectangleRec({wall.x + 8.0f, wall.y + 8.0f, wall.width - 16.0f, wall.height - 16.0f}, ColorLerp(YELLOW, BLACK, 0.5f));
    }
    for (const MovingWall& mw : movingWalls) {
        DrawRectangleRec(mw.rect, YELLOW);
        DrawRectangleLinesEx({ mw.rect.x + 8.0f, mw.rect.y + 8.0f, mw.rect.width - 16.0f, mw.rect.height - 16.0f }, 3.0f, ColorLerp(YELLOW, BLACK, 0.5f));
    }
}