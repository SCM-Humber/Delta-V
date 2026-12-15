#include "entities/PlayerShip.h"
#include <cmath>

void PlayerShip::Init(Vector2 startPos) {
    pos = startPos;
    vel = { 0.0f, 0.0f };
    angle = 0.0f;
    thrusting = false;
	alive = true;
	fireQueued = false;
	fireCooldown = 0.0f;
    maxShots = 5;

    sounds.unloadSounds();
    sounds.addSounds({
        SoundManager::Sounds::EntityThrust,
        SoundManager::Sounds::EntityShoot,
        SoundManager::Sounds::EntityDie
    });
    sounds.loadSounds();
}

void PlayerShip::Kill() {
    alive = false;
    thrusting = false;
    vel = { 0.0f, 0.0f };
    fireQueued = false;
    sounds.playSound(SoundManager::Sounds::EntityDie);
}

void PlayerShip::Update() {
    if (!alive) {
        if (sounds.isPlaying(SoundManager::Sounds::EntityThrust)) {
            sounds.stopSound(SoundManager::Sounds::EntityThrust);
        }
        return;
    }
    if (input.FireWeapon.Pressed()) fireQueued = true;
    if (thrusting) {
        if (!sounds.isPlaying(SoundManager::Sounds::EntityThrust)) {
            sounds.playSound(SoundManager::Sounds::EntityThrust);
        }
    } else {
        sounds.stopSound(SoundManager::Sounds::EntityThrust);
    }
}

void PlayerShip::HandleInput(float dt) {

    if (input.QuickTurn.Held()) turnSpeed = 8.0f;
    else turnSpeed = 4.0f;

    if (input.TurnLeft.Held())  angle -= turnSpeed * dt;
    if (input.TurnRight.Held()) angle += turnSpeed * dt;

    thrusting = input.Accelerate.Held();
    if (thrusting) {
        Vector2 facing = { sinf(angle), -cosf(angle) };
        vel.x += facing.x * thrustAccel * dt;
        vel.y += facing.y * thrustAccel * dt;
    }
}
void PlayerShip::BounceBounds(Rectangle b) {
    float left = b.x + radius, right = b.x + b.width - radius;
    float top = b.y + radius, bottom = b.y + b.height - radius;

    // fabsf forces the velocity sign so the ship can't get stuck in a wall
    if (pos.x < left) { pos.x = left;   vel.x = fabsf(vel.x) * bounceStrength;}
    if (pos.x > right) { pos.x = right;  vel.x = -fabsf(vel.x) * bounceStrength;}
    if (pos.y < top) { pos.y = top;    vel.y = fabsf(vel.y) * bounceStrength;}
    if (pos.y > bottom) { pos.y = bottom; vel.y = -fabsf(vel.y) * bounceStrength;}
}

// Bounce OFF the outside of a rectangle (obstacles)
void PlayerShip::BounceOff(Rectangle r) {
    // Closest point on the rectangle to the ship's center
    float closeX = fmaxf(r.x, fminf(pos.x, r.x + r.width));
    float closeY = fmaxf(r.y, fminf(pos.y, r.y + r.height));

    float deltaX = pos.x - closeX;
    float deltaY = pos.y - closeY;
    float distSq = deltaX * deltaX + deltaY * deltaY;

    if (distSq >= radius * radius) return;   // not touching

    Vector2 normal;   // direction pointing away from the wall
    float push;       // how far to move the ship out

    if (distSq > 0.0001f) {
        // Normal case: ship edge overlaps the wall
        float dist = sqrtf(distSq);
        normal = { deltaX / dist, deltaY / dist };
        push = radius - dist;
    }
    else {
        // Ship center ended up inside the wall: exit through the nearest side
        float toLeft = pos.x - r.x;
        float toRight = r.x + r.width - pos.x;
        float toTop = pos.y - r.y;
        float toBottom = r.y + r.height - pos.y;
        float m = fminf(fminf(toLeft, toRight), fminf(toTop, toBottom)); //Find the shortest of the 4 distances

        if (m == toLeft)       normal = { -1.0f, 0.0f };
        else if (m == toRight) normal = { 1.0f, 0.0f };
        else if (m == toTop)   normal = { 0.0f, -1.0f };
        else                   normal = { 0.0f,  1.0f };

        push = m + radius;
    }

    // Move out of the wall
    pos.x += normal.x * push;
    pos.y += normal.y * push;

    // Reflect velocity, only if moving into a wall
    float vn = vel.x * normal.x + vel.y * normal.y; //Dot product
    if (vn < 0.0f) {
        float j = -(1.0f + bounceStrength) * vn;
        vel.x += normal.x * j;
        vel.y += normal.y * j;
    }
}

void PlayerShip::FixedUpdate(float dt, ProjectileManager& proj) {
    if (!alive) return;
    HandleInput(dt);

    fireCooldown -= dt;
    if (fireQueued) {
        fireQueued = false;
        if (fireCooldown <= 0.0f && proj.CountActive(Faction::Player) < maxShots) {
            Vector2 facing = { sinf(angle), -cosf(angle) };
            Vector2 tip = { pos.x + facing.x * radius, pos.y + facing.y * radius };
            proj.Spawn(tip, facing, 20.0f, bulletSpeed, Faction::Player, 1, 5.0f, SKYBLUE);
            sounds.playSound(SoundManager::Sounds::EntityShoot);
            fireCooldown = fireRate;
        }
    }

    float damp = expf(-drag * dt);
    vel.x *= damp;
    vel.y *= damp;

    // Speed clamp
    float speed = sqrtf(vel.x * vel.x + vel.y * vel.y);
    if (speed > maxSpeed) {
        vel.x *= maxSpeed / speed;
        vel.y *= maxSpeed / speed;
    }

    pos.x += vel.x * dt;
    pos.y += vel.y * dt;
}

void PlayerShip::Draw() const {
    /*if (!alive) return;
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

    if (thrusting) {
        float flicker = 0.9f + 0.4f * GetRandomValue(0, 100) / 100.0f;
        Vector2 flame = xform({ 0.0f, radius * flicker });
        DrawLineEx(xform({ -radius * 0.25f, radius * 0.45f }), flame, 3.0f, ORANGE);
        DrawLineEx(xform({ radius * 0.25f, radius * 0.45f }), flame, 3.0f, ORANGE);
    }*/

    if (!alive) return;

    float s = std::sinf(angle);
    float c = std::cosf(angle);
    auto xform = [&](Vector2 p) -> Vector2 {
        return { pos.x + p.x * c - p.y * s,
                 pos.y + p.x * s + p.y * c };
        };

    // Draw the flame first so its base tucks cleanly behind the ship's rear notch
    if (thrusting) {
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