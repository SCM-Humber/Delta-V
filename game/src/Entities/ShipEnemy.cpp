#include "entities/ShipEnemy.h"

std::unique_ptr<ShipEnemy> ShipEnemy::Create(Vector2 pos, std::string name) {
    std::ifstream file("game/json/Enemies.json"); // Adjust path to match your working directory
    if (!file.is_open()) {
        TraceLog(LOG_ERROR, "ShipEnemy::Create: Could not open Enemies.json");
        return nullptr;
    }

    json data;
    file >> data;

    for (const auto& entry : data.at("Enemies")) {
        if (entry.at("name").get<std::string>() == name) {
            auto enemy = std::make_unique<ShipEnemy>();
            entry.get_to(*enemy);
            enemy->pos = pos;
            enemy->vel = { 0.0f, 0.0f };
            return enemy;
        }
    }

    //TraceLog(LOG_ERROR, "ShipEnemy::Create: Enemy named %d not found in JSON", name);
    return nullptr;
}

void ShipEnemy::ChasePlayer(float dt, PlayerShip& player) {
    stateTimer += dt;

    if (stateTimer < 1.5f) {
        // Phase 1: Turn toward the player
        isThrusting = false;
        LookAtPlayer(player, dt);
    }
    else if (stateTimer < 2.2f) {
        // Phase 2: Stop turning and burst forward
        isThrusting = true;
        float rad = angle * DEG2RAD;
        vel.x += cosf(rad) * accel * dt;
        vel.y += sinf(rad) * accel * dt;
    }
    else {
        stateTimer = 0.0f;
    }
}

void ShipEnemy::FixedUpdate(float dt, PlayerShip& player, ProjectileManager& proj) {
    ChasePlayer(dt, player);

    float damp = expf(-drag * dt);
    vel.x *= damp;
    vel.y *= damp;

    // Speed clamp
    float speed = sqrtf(vel.x * vel.x + vel.y * vel.y);
    if (speed > maxSpeed && speed > 0.0f) {
        vel.x *= maxSpeed / speed;
        vel.y *= maxSpeed / speed;
    }

    pos.x += vel.x * dt;
    pos.y += vel.y * dt;
}

void ShipEnemy::Draw() const {
    /*auto xform = [&](Vector2 p) -> Vector2 {
        float rad = (angle + 90.0f) * DEG2RAD;
        float s = sinf(rad), c = cosf(rad);
        return { pos.x + p.x * c - p.y * s,
                 pos.y + p.x * s + p.y * c };
        };

    Vector2 nose = xform({ 0.0f, -radius });
    Vector2 left = xform({ -radius * 0.7f, radius * 0.7f });
    Vector2 right = xform({ radius * 0.7f, radius * 0.7f });
    Vector2 notch = xform({ 0.0f, radius * 0.35f });

    DrawLineEx(nose, left, 3.0f, color);
    DrawLineEx(left, notch, 3.0f, color);
    DrawLineEx(notch, right, 3.0f, color);
    DrawLineEx(right, nose, 3.0f, color);

    if (isThrusting) {
        float flicker = 0.9f + 0.4f * GetRandomValue(0, 100) / 100.0f;
        Vector2 flame = xform({ 0.0f, radius * flicker });
        DrawLineEx(xform({ -radius * 0.25f, radius * 0.45f }), flame, 3.0f, ORANGE);
        DrawLineEx(xform({ radius * 0.25f, radius * 0.45f }), flame, 3.0f, ORANGE);
    }*/

    float rad = (angle + 90.0f) * DEG2RAD;
    float s = std::sinf(rad);
    float c = std::cosf(rad);
    auto xform = [&](Vector2 p) -> Vector2 {
        return { pos.x + p.x * c - p.y * s,
                 pos.y + p.x * s + p.y * c };
        };

    // Draw the flame first so its base tucks cleanly behind the ship's rear notch
    if (isThrusting) {
        float flicker = 0.9f + 0.4f * GetRandomValue(0, 100) / 100.0f;

        auto drawFlame = [&](float inset, Color col) {
            float baseHalfW = std::max(1.0f, radius * 0.25f - inset);
            float baseY = radius * 0.45f;
            float tipY = std::max(baseY + 2.0f, radius * flicker - inset * 1.5f);

            // Upward-pointing triangle (CCW winding in screen space: tip -> leftBase -> rightBase)
            Vector2 flameTip = xform({ 0.0f, tipY });
            Vector2 flameLeft = xform({ -baseHalfW, baseY });
            Vector2 flameRight = xform({ baseHalfW, baseY });

            DrawTriangle(flameTip, flameRight, flameLeft, col);
            };

        // Back flame (ORANGE) + inset inner core (YELLOW)
        drawFlame(0.0f, ORANGE);
        drawFlame(4.0f, YELLOW);
    }

    // Helper to draw the ship chevron rotated by `angle`
    auto drawShipChevron = [&](float inset, Color col) {
        float r = std::max(1.0f, radius - inset);

        // Local coordinates match your original ship proportions, rotated via xform
        Vector2 nose = xform({ 0.0f, -r });
        Vector2 left = xform({ -r * 0.7f, r * 0.7f });
        Vector2 right = xform({ r * 0.7f, r * 0.7f });
        Vector2 notch = xform({ 0.0f, r * 0.35f });

        // Screen-space CCW winding: (nose -> left -> notch) and (nose -> notch -> right)
        DrawTriangle(nose, left, notch, col);
        DrawTriangle(nose, notch, right, col);
        };

    // Back hull uses the ship's color, front inset hull uses a slightly darker/tinted shade
    drawShipChevron(0.0f, color);
    drawShipChevron(8.0f, ColorLerp(color, BLACK, 0.5f));
}
