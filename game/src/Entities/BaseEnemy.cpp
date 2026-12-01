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

void BaseEnemy::CollidePair(BaseEnemy& a, BaseEnemy& b){
    Vector2 d = Vector2Subtract(b.pos, a.pos);
    float distSq = d.x * d.x + d.y * d.y;
    float minDist = a.radius + b.radius;
    if (distSq >= minDist * minDist) return;  // not touching

    float dist = sqrtf(distSq);
    Vector2 n = (dist > 0.0001f) ? Vector2{ d.x / dist, d.y / dist }
    : Vector2{ 1.0f, 0.0f };   // exactly stacked: pick any axis

    // Mass proportional to area, so big rocks shove small ones around
    float massA = a.radius * a.radius;
    float massB = b.radius * b.radius;

    // Push them apart so they stop overlapping (lighter one moves more)
    float overlap = minDist - dist;
    float total = massA + massB;
    a.pos = Vector2Subtract(a.pos, Vector2Scale(n, overlap * (massB / total)));
    b.pos = Vector2Add(b.pos, Vector2Scale(n, overlap * (massA / total)));

    // speed along the collision normal
    Vector2 rel = Vector2Subtract(a.vel, b.vel);
    float vn = rel.x * n.x + rel.y * n.y;
    if (vn <= 0.0f) return; // already separating

    float e = fminf(a.bounceStrength, b.bounceStrength);
    float impulse = (1.0f + e) * vn / (1.0f / massA + 1.0f / massB);

    a.vel = Vector2Subtract(a.vel, Vector2Scale(n, impulse / massA));
    b.vel = Vector2Add(b.vel, Vector2Scale(n, impulse / massB));
}

void BaseEnemy::CollideEnemies(std::vector<BaseEnemy>& list) {
    for (size_t i = 0; i < list.size(); ++i) {
        for (size_t k = i + 1; k < list.size(); ++k) {
            CollidePair(list[i], list[k]);
        }
    }
}
