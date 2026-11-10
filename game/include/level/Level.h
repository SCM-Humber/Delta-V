#pragma once
#include <raylib.h>
#include <vector>

class PlayerShip;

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
    void Draw() const;

    bool ObstructsShot(Vector2 center, float radius) const; //Projectile collision 

    Vector2   GetSpawn()  const { return spawn; }
    Rectangle GetBounds() const { return bounds; }

private:
    Rectangle bounds = { 20.0f, 20.0f, 1880.0f, 1040.0f };
    Vector2   spawn  = { 960.0f, 540.0f };
    std::vector<Rectangle> walls;
};
