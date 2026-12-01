#include <entities/BaseEnemy.h>
#include <cmath>

std::unique_ptr<BaseEnemy> BaseEnemy::Create(Vector2 pos, std::string name) {
    std::ifstream file("game/json/Enemies.json"); // Adjust path to match your working directory
    if (!file.is_open()) {
        TraceLog(LOG_ERROR, "BaseEnemy::Create: Could not open Enemies.json");
        return nullptr;
    }

    json data;
    file >> data;

    for (const auto& entry : data.at("Enemies")) {
        if (entry.at("name").get<std::string>() == name) {
            auto enemy = std::make_unique<BaseEnemy>();
            entry.get_to(*enemy);
            enemy->pos = pos;
            enemy->MoveDirInit();
            return enemy;
        }
    }

    //TraceLog(LOG_ERROR, "BaseEnemy::Create: Enemy named %d not found in JSON", name);
    return nullptr;
}

void BaseEnemy::MoveDirInit() {
    if (isInit) return;

    float randomAngle = static_cast<float>(GetRandomValue(0, 628)) / 100.0f;

    // Choose an initial speed (e.g., half of maxSpeed)
    float startSpeed = maxSpeed;

    // Setting initial velocity 
    vel.x = cosf(randomAngle) * startSpeed;
    vel.y = sinf(randomAngle) * startSpeed;

    isInit = true;
}

void BaseEnemy::LookAtPlayer(PlayerShip& player) {
    float dx = player.GetPos().x - pos.x;
    float dy = player.GetPos().y - pos.y;
    angle = atan2f(dy, dx) * RAD2DEG;
}

void BaseEnemy::HandleEnemyMovement(float dt) {
    vel.x += accel * dt;
    vel.y += accel * dt;
}

void BaseEnemy::Launch(Vector2 dir){
	vel = { dir.x * maxSpeed, dir.y * maxSpeed };
	isInit = true;
}

void BaseEnemy::ChasePlayer(PlayerShip& player) {

}

void BaseEnemy::FixedUpdate(float dt, PlayerShip& player, ProjectileManager& proj) {

    MoveDirInit();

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

void BaseEnemy::TurretFixedUpdate(float dt, ProjectileManager& proj) {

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

void BaseEnemy::Draw() const {

    //draws asteroids
    if (name == "Large Asteroid") {
        DrawCircleV(pos, radius, color);
    }

    if (name == "Medium Asteroid") {
        DrawCircleV(pos, radius, color);
    }

    if (name == "Small Asteroid") {
        DrawCircleV(pos, radius, color);
    }

    //draws ship enemy
    if (name == "Chaser") {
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

    //draws turret enemy
    if (name == "Turret") {
        Rectangle recBarrel = { pos.x, pos.y, barrelLength, barrelWidth };

        //puts the barrel in center
        Vector2 barrelOrign = { 0.0f, barrelWidth / 2.0f };

        //draws barrel
        DrawRectanglePro(recBarrel, barrelOrign, angle, RED);

        DrawCircleV(pos, radius, color);
        DrawCircleV(pos, radius / 5.0f, DARKGRAY);
    }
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

void BaseEnemy::BounceOff(Rectangle r) {

    // Closest point on the rectangle to the sprite's center
    float closeX = fmaxf(r.x, fminf(pos.x, r.x + r.width));
    float closeY = fmaxf(r.y, fminf(pos.y, r.y + r.height));

    float deltaX = pos.x - closeX;
    float deltaY = pos.y - closeY;
    float distSq = deltaX * deltaX + deltaY * deltaY;

    if (distSq >= radius * radius) return;   // not touching

    TraceLog(LOG_INFO, "BounceOff pos(%.1f,%.1f) r=%.1f rect(%.1f,%.1f,%.1f,%.1f) distSq=%.2f",
        pos.x, pos.y, radius, r.x, r.y, r.width, r.height, distSq);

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
