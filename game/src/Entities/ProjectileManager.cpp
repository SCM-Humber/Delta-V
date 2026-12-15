#include "entities/ProjectileManager.h"
#include "level/Level.h"

void ProjectileManager::Clear() {
    for (auto& p : pool) p.active = false;
}

void ProjectileManager::Spawn(Vector2 pos, Vector2 dir, float radius, float speed, Faction f,
    int damage, float lifetime, Color color) {
    for (auto& p : pool) {
        if (p.active) continue;
        p = Projectile{};                       // reset everything
        p.pos = pos;
        p.vel = { dir.x * speed, dir.y * speed };
        p.radius = radius;
        p.faction = f;
        p.damage = damage;
        p.life = lifetime;
        p.color = color;
        p.active = true;
        return;
    }
}

void ProjectileManager::FixedUpdate(float dt, const Level& level) {
    for (auto& p : pool) {
        if (!p.active) continue;
        p.pos.x += p.vel.x * dt;
        p.pos.y += p.vel.y * dt;
        p.life -= dt;
        if (p.life <= 0.0f || level.ObstructsShot(p.pos, p.radius)) p.active = false;
    }
}

void ProjectileManager::Draw() const {
    for (const auto& p : pool)
        if (p.active) {
            DrawCircleV(p.pos, p.radius, WHITE);
            DrawCircleV(p.pos, p.radius - 4.0f, p.color);
        }
}

int ProjectileManager::CountActive(Faction f) const {
    int n = 0;
    for (const auto& p : pool) if (p.active && p.faction == f) ++n;
    return n;
}
