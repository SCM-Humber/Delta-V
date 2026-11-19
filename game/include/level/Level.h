#pragma once
#include "entities/BaseEnemy.h"
#include <raylib.h>
#include <vector>

class PlayerShip;

struct MovingWall {
    Rectangle rect; // current shape and location
    Vector2 from, to; // start and end positions of top left corner
    float speed; // pixels per second
    float t = 0.0f; // progress between to and from
    int dir = 1; // 1 = moving to end point -1 = moving to start point
};

// A level = an outer border + any number of solid rectangular walls.
// Build one with the functions below (see Levels.cpp for examples).
// I have ideas about how to use this to manage enemy waves as well.
class Level {
public:
    void Clear();                                          // remove all walls
    void SetBounds(float x, float y, float w, float h);    // outer border
    void SetSpawn(float x, float y);                       // where the player starts
    void AddWall(float x, float y, float w, float h);      // x,y = TOP-LEFT corner

    // Bounces the ship off the border and every wall
    void Collide(PlayerShip& ship) const;
    void AsteroidCollide(BaseEnemy& a) const;
    void Draw() const;

    bool ObstructsShot(Vector2 center, float radius) const; //Projectile collision 

    void AddMovingWall(float x, float y, float w, float h, float toX, float toY, float speed);
    void FixedUpdate(float dt);

    Vector2   GetSpawn()  const { return spawn; };
    Rectangle GetBounds() const { return bounds; };

private:
    Rectangle bounds = { 20.0f, 20.0f, 1880.0f, 1040.0f };
    Vector2   spawn = { 1860.0f, 540.0f };
    std::vector<Rectangle> walls;
    std::vector<MovingWall> movingWalls;
};