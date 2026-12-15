#include "entities/TurretEnemy.h"

std::unique_ptr<TurretEnemy> TurretEnemy::Create(Vector2 pos, std::string name) {
    std::ifstream file("game/json/Enemies.json"); // Adjust path to match your working directory
    if (!file.is_open()) {
        TraceLog(LOG_ERROR, "TurretEnemy::Create: Could not open Enemies.json");
        return nullptr;
    }

    json data;
    file >> data;

    for (const auto& entry : data.at("Enemies")) {
        if (entry.at("name").get<std::string>() == name) {
            auto enemy = std::make_unique<TurretEnemy>();
            entry.get_to(*enemy);
            enemy->pos = pos;
            enemy->MoveDirInit();
            return enemy;
        }
    }

    //TraceLog(LOG_ERROR, "TurreEnemy::Create: Enemy named %d not found in JSON", name);
    return nullptr;
}


void TurretEnemy::FixedUpdate(float dt, PlayerShip& player, ProjectileManager& proj) {

    LookAtPlayer(player, dt);

    fireCooldown -= dt;
    if (fireQueued) {
        if (fireCooldown <= 0.0f && proj.CountActive(Faction::Enemy) < maxShots) {
            float rad = angle * DEG2RAD;
            Vector2 facing = { cosf(rad), sinf(rad) };
            Vector2 tip = { pos.x + facing.x * barrelLength, pos.y + facing.y * barrelLength };
            proj.Spawn(tip, facing, 30.0f, bulletSpeed, faction, 1, 5.0f, PINK);
            fireCooldown = fireRate;
        }
    }
}

void TurretEnemy::Draw() const {
    Rectangle recBarrelOutline = { pos.x, pos.y, barrelLength, barrelWidth };
    Rectangle recBarrel = { pos.x + 8.0f, pos.y + 8.0f, barrelLength - 8.0f, barrelWidth - 8.0f };

    //puts the barrel in center
    Vector2 barrelOrign = { 0.0f, barrelWidth / 2.0f };

    // Draw Outline
    DrawCircleV(pos, radius, color);
    // Draw Barrel
    DrawRectanglePro(recBarrelOutline, barrelOrign, angle, color);
    // Draw Fill
    DrawCircleV(pos, radius - 8.0f, ColorLerp(color, BLACK, 0.55f));
    // Draw Pivot
    DrawCircleV(pos, radius / 5.0f, Fade(BLACK, 0.25f));
}