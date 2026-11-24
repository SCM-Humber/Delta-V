#include "core/DamageComponent.h"
#include <raymath.h>

namespace {

    const BaseEnemy* FindTemplate(const std::vector<BaseEnemy>& templates, const std::string& name) {
        for (const BaseEnemy& t : templates)
            if (t.name == name) return &t;
        return nullptr;
    }

    void SpawnFragments(const BaseEnemy& parent, const Projectile& shot,
        const std::vector<BaseEnemy>& templates,
        std::vector<BaseEnemy>& out) {
        if (parent.splitInto.empty()) return; // ships and small asteroids just die

        const BaseEnemy* tmpl = FindTemplate(templates, parent.splitInto);
        if (!tmpl) return;

        // Direction pointing away from the impact point
        Vector2 away = Vector2Subtract(parent.pos, shot.pos);
        if (Vector2LengthSqr(away) < 0.0001f) away = shot.vel; // dead-center hit. avoids a divide by 0
        away = Vector2Normalize(away);

        const float splitAngle = 45.0f * DEG2RAD;
        for (float side : { -1.0f, 1.0f }) { // runs once for -45 degrees and once for +45 degrees
            Vector2 dir = Vector2Rotate(away, side * splitAngle);

            BaseEnemy child = *tmpl;
            child.pos = Vector2Add(parent.pos, Vector2Scale(dir, child.radius * 1.5f));
            child.Launch(dir);
            out.push_back(child);
        }
    }
}

bool Damage::ShipHitByEnemy(const PlayerShip& ship, const std::vector<BaseEnemy>& enemies) {
    if (!ship.IsAlive()) return false; 
    for (const BaseEnemy& e : enemies)
        if (CheckCollisionCircles(ship.GetPos(), ship.GetRad(), e.pos, e.radius)) return true;
    return false;
}

void Damage::ResolvePlayerShots(ProjectileManager& projectiles,
    std::vector<BaseEnemy>& enemies,
    const std::vector<BaseEnemy>& templates) {
    std::vector<BaseEnemy> born;   // fragments are added after the loop so we never grow 'enemies' mid-iteration

    for (Projectile& p : projectiles.All()) {
        if (!p.active || p.faction != Faction::Player) continue;

        for (size_t i = 0; i < enemies.size(); ++i) {
            if (!CheckCollisionCircles(p.pos, p.radius, enemies[i].pos, enemies[i].radius)) continue;

            p.active = false;
            SpawnFragments(enemies[i], p, templates, born);   // must come before the erase
            enemies.erase(enemies.begin() + i);
            break;                                            // one bullet, one hit
        }
    }

    enemies.insert(enemies.end(), born.begin(), born.end());
}