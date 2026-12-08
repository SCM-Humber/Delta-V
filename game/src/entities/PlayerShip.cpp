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
    if (IsKeyPressed(KEY_SPACE)) fireQueued = true;
    if (thrusting) {
        if (!sounds.isPlaying(SoundManager::Sounds::EntityThrust)) {
            sounds.playSound(SoundManager::Sounds::EntityThrust);
        }
    } else {
        sounds.stopSound(SoundManager::Sounds::EntityThrust);
    }
}

void PlayerShip::HandleInput(float dt) {

    if (IsKeyDown(KEY_LEFT_SHIFT)) turnSpeed = 8.0f;
    else turnSpeed = 4.0f;

    if (IsKeyDown(KEY_A) || IsKeyDown(KEY_LEFT))  angle -= turnSpeed * dt;
    if (IsKeyDown(KEY_D) || IsKeyDown(KEY_RIGHT)) angle += turnSpeed * dt;

    thrusting = IsKeyDown(KEY_W) || IsKeyDown(KEY_UP);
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
            proj.Spawn(tip, facing, bulletSpeed, Faction::Player);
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
    if (!alive) return;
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
    }
}