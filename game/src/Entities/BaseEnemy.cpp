#include "core/BaseEnemy.h"
#include <cmath>


void BaseEnemy::HandleEnemyMovement(float dt) {
    vel.x += accel * dt;
    vel.y += accel * dt;
}

void BaseEnemy::FixedUpdate(float dt) {

    HandleEnemyMovement(dt);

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

void BaseEnemy::Draw() const {

    DrawCircleLinesV(pos, radius, color);
}

void BaseEnemy::BounceBounds(Rectangle bounds) {
    float left = bounds.x + radius, right = bounds.x + bounds.width - radius;
    float top = bounds.y + radius, bottom = bounds.y + bounds.height - radius;

    // fabsf forces the velocity sign so the enemy can't get stuck in a wall
    if (pos.x < left) { pos.x = left;   vel.x = fabsf(vel.x) * bounceStrength; }
    if (pos.x > right) { pos.x = right;  vel.x = -fabsf(vel.x) * bounceStrength; }
    if (pos.y < top) { pos.y = top;    vel.y = fabsf(vel.y) * bounceStrength; }
    if (pos.y > bottom) { pos.y = bottom; vel.y = -fabsf(vel.y) * bounceStrength; }
}

void BaseEnemy::BounceOff(Rectangle wall) {
    // Closest point on the rectangle to the sprite's center
    float closeX = fmaxf(wall.x, fminf(pos.x, wall.x + wall.width));
    float closeY = fmaxf(wall.y, fminf(pos.y, wall.y + wall.height));

    float deltaX = pos.x - closeX;
    float deltaY = pos.y - closeY;
    float distSq = deltaX * deltaX + deltaY * deltaY;

    if (distSq >= radius * radius) return;   // not touching

    Vector2 normal;   // direction pointing away from the wall
    float push;       // how far to move the enemy out

    if (distSq > 0.0001f) {
        // Normal case: enemy edge overlaps the wall
        float dist = sqrtf(distSq);
        normal = { deltaX / dist, deltaY / dist };
        push = radius - dist;
    }
    else {
        // Enemy center ended up inside the wall: exit through the nearest side
        float toLeft = pos.x - wall.x;
        float toRight = wall.x + wall.width - pos.x;
        float toTop = pos.y - wall.y;
        float toBottom = wall.y + wall.height - pos.y;
        float m = fminf(fminf(toLeft, toRight), fminf(toTop, toBottom)); //Find the shortest of the 4 distances

        if (m == toLeft)       normal = { -1.0f, 0.0f };
        else if (m == toRight) normal = { 1.0f, 0.0f };
        else if (m == toTop)   normal = { 0.0f, -1.0f };
        else                   normal = { 0.0f,  1.0f };

        push = m + radius;
    }
}

