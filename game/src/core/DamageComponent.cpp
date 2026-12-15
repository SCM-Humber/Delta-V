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

    void SpawnFragments(const BaseEnemy& parent, const Projectile& shot,
        std::vector<std::unique_ptr<BaseEnemy>>& out) {
        if (parent.splitInto.empty()) return; // ships and small asteroids just die

        // Direction pointing away from the impact point
        Vector2 away = Vector2Subtract(parent.pos, shot.pos);
        if (Vector2LengthSqr(away) < 0.0001f) away = shot.vel; // dead-center hit. avoids a divide by 0
        away = Vector2Normalize(away);

        const float splitAngle = 45.0f * DEG2RAD;
        for (float side : { -1.0f, 1.0f }) { // runs once for -45 degrees and once for +45 degrees
            Vector2 dir = Vector2Rotate(away, side * splitAngle);

            std::unique_ptr<BaseEnemy> child = BaseEnemy::Create(parent.pos, parent.splitInto);
            if (!child) return; // Create() already logged why (bad splitInto name or JSON path)

            child->pos = Vector2Add(parent.pos, Vector2Scale(dir, child->radius * 1.5f));
            child->Launch(dir);
            out.push_back(std::move(child));
        }
    }
}

bool Damage::ShipHitByEnemy(const PlayerShip& ship, const std::vector<std::unique_ptr<BaseEnemy>>& enemies) {
    if (!ship.IsAlive()) return false;
    for (const std::unique_ptr<BaseEnemy>& e : enemies) {
        if (e->health <= 0) continue;   // already shot this step and just waiting for the spawner to remove it
        if (CheckCollisionCircles(ship.GetPos(), ship.GetRad(), e->pos, e->radius)) return true;
    }
    return false;
}

bool Damage::ShipHitByEnemyProj(const PlayerShip& ship, ProjectileManager& projectiles) {
    if (!ship.IsAlive()) return false;
    for (Projectile& p : projectiles.All()) {
        if (p.faction != Faction::Enemy) continue;
        if (CheckCollisionCircles(ship.GetPos(), ship.GetRad(), p.pos, p.radius)) return true;
    }
    return false;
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
void Damage::ResolvePlayerShots(ProjectileManager& projectiles,
    std::vector<std::unique_ptr<BaseEnemy>>& enemies) {
    std::vector<std::unique_ptr<BaseEnemy>> born;   // fragments are added after the loop so we never grow 'enemies' mid-iteration

    for (Projectile& p : projectiles.All()) {
        if (!p.active || p.faction != Faction::Player) continue;

        for (auto& enemy : enemies) {
            if (enemy->health <= 0) continue;   // already hit earlier this step, just waiting to be removed
            if (!CheckCollisionCircles(p.pos, p.radius, enemy->pos, enemy->radius)) continue;

            p.active = false;
            enemy->health = 0;                  // the Spawner removes it on its next Update()
            SpawnFragments(*enemy, p, born);
            break;                              // one bullet, one hit
        }
    }

    enemies.insert(enemies.end(), std::make_move_iterator(born.begin()), std::make_move_iterator(born.end()));
}