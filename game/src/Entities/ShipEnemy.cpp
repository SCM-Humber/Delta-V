#include "entities/ShipEnemy.h"

void ShipEnemy::ChasePlayer(PlayerShip s) {
    //to look at the player (currently having a problem with it)
    float dx = s.GetPos().x - pos.x;
    float dy = s.GetPos().y - pos.y;
    angle = atan2f(dy, dx) * RAD2DEG;
}

void ShipEnemy::Draw() const {
    auto xform = [&](Vector2 p) -> Vector2 {
        float s = sinf(angle), c = cosf(angle);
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
    }
}
