#pragma once
#include "entities/Projectile.h"
#include <vector>

class Level;

class ProjectileManager {
public:
    ProjectileManager() : pool(250) {}

    void Clear();
    void Spawn(Vector2 pos, Vector2 dir, float radius, float speed, Faction f,
        int damage = 1, float lifetime = 5.0, Color color = SKYBLUE);
    void FixedUpdate(float dt, const Level& level);
    void Draw() const;

    int CountActive(Faction f) const;
    std::vector<Projectile>& All() { return pool; }

private:
    std::vector<Projectile> pool;
};