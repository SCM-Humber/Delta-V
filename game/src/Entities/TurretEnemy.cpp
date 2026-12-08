#include "entities/TurretEnemy.h"

void TurretEnemy::FixedUpdate(float dt, PlayerShip& player, ProjectileManager& proj) {

    LookAtPlayer(player);

    fireCooldown -= dt;
    if (fireQueued) {
        if (fireCooldown <= 0.0f && proj.CountActive(Faction::Enemy) < maxShots) {
            Vector2 facing = { sinf(angle), -cosf(angle) };
            Vector2 tip = { pos.x + facing.x * barrelLength, pos.y + facing.y * barrelLength };
            proj.Spawn(tip, facing, bulletSpeed, Faction::Enemy);
            fireCooldown = fireRate;
        }
    }
}

void TurretEnemy::Draw() const {
    Rectangle recBarrel = { pos.x, pos.y, barrelLength, barrelWidth };

    //puts the barrel in center
    Vector2 barrelOrign = { 0.0f, barrelWidth / 2.0f };

    //draws barrel
    DrawRectanglePro(recBarrel, barrelOrign, angle, RED);

    DrawCircleV(pos, radius, color);
    DrawCircleV(pos, radius / 5.0f, DARKGRAY);
}
