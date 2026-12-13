#include "core/Spawner.h"
#include <raylib.h>
#include <raymath.h>
#include <algorithm>
#include <cmath>

Spawner::Spawner(Vector2 position) {
    AddSpawnPoint(position);
}

Spawner& Spawner::AddSpawnPoint(Vector2 position) {
    spawnPoints.push_back({ position });
    return *this;   // allows chaining
}

Spawner& Spawner::AddWave(SpawnWave wave) {
    waves.push_back(std::move(wave));
    return *this;
}

//
void Spawner::Start() {
    spawnQueue.clear();
    nextToSpawn = 0;
    currentWave = 0;

    // if there are no spawnPoints or waves, set wave state to finished and return.
    if (spawnPoints.empty()) {
        TraceLog(LOG_ERROR, "Spawner::Start: no spawn points added, nothing will spawn");
        state = State::Finished;
        return;
    }
    if (waves.empty()) {
        state = State::Finished;
        return;
    }
    BeginWave();
}

void Spawner::Stop() {
    state = State::Idle;
    spawnQueue.clear();
    nextToSpawn = 0;
}

void Spawner::Clear() {
    enemies.clear();
}

// build the spawn queue and and start the delay timer before the wave starts
void Spawner::BeginWave() {
    const SpawnWave& wave = waves[currentWave];

    spawnQueue.clear();
    nextToSpawn = 0;
    for (const SpawnGroup& group : wave.groups) {
        for (int i = 0; i < group.count; i++) {
            spawnQueue.push_back(group.enemyName);
        }
    }

    timer = wave.startDelay;
    state = State::Delay;
}

void Spawner::AdvanceWave() {
    currentWave++;

    // that was the last wave: stop here instead of wrapping back to wave 1
    if (currentWave >= static_cast<int>(waves.size())) {
        currentWave = static_cast<int>(waves.size()) - 1;   // keep the HUD showing the last real wave
        state = State::Finished;
        return;
    }
    BeginWave();
}

void Spawner::Update(float dt) {
    RemoveDead();

    switch (state) {
    case State::Idle:
    case State::Finished:
        break;

    case State::Delay:
        timer -= dt;
        if (timer <= 0.0f) {
            timer = 0.0f;   // how long before the first enemy starts spawning
            state = State::Spawning;
        }
        break;

    case State::Spawning: {
        const float interval = waves[currentWave].spawnInterval;
        timer -= dt;

        // while loop to go through the spawnQueue and spawn enemies
        while (timer <= 0.0f && nextToSpawn < spawnQueue.size()) {
            SpawnOne(spawnQueue[nextToSpawn]);
            nextToSpawn++;
            timer += interval;
        }
        // once finished spawning move to clearing state
        if (nextToSpawn >= spawnQueue.size()) {
            state = State::Clearing;
        }
        break;
    }
                        // if there are no more enemies go to the next wave
    case State::Clearing:
        if (enemies.empty()) {
            AdvanceWave();
        }
        break;
    }
}

void Spawner::SpawnOne(const std::string& enemyName) {
    unique_ptr<BaseEnemy> enemy;
    if (enemyName == "Chaser") {
        enemy = ShipEnemy::Create(PickSpawnPos(), enemyName);
    } else if (enemyName == "Turret") {
        enemy = TurretEnemy::Create(PickSpawnPos(), enemyName);
    } else {
        enemy = BaseEnemy::Create(PickSpawnPos(), enemyName);
    }
    if (!enemy) {
        // skip so the wave still progresses
        TraceLog(LOG_WARNING, "Spawner: could not create enemy '%s' (check the name and path of Enemies.json), skipping it", enemyName.c_str());
        return;
    }
    enemies.push_back(std::move(enemy));
}

// Leavin this intact in case we want to re-implement random spawning later
// For now it's not being used.
Vector2 Spawner::RandomSpawnPos() const {
    size_t index;
    // get a random spawnpoint to spawn enemy
    index = static_cast<size_t>(GetRandomValue(0, static_cast<int>(spawnPoints.size()) - 1));
    const SpawnPoint& sp = spawnPoints[index];
    return sp.pos;
}

Vector2 Spawner::PickSpawnPos() {
    const SpawnPoint& sp = spawnPoints[spawnPosIndex];
    if (spawnPosIndex >= spawnPoints.size() - 1)
    { spawnPosIndex = 0; }
    else { ++spawnPosIndex; }
    return sp.pos;
}

// remove any enemies that have a health of 0 or lower
void Spawner::RemoveDead() {
    enemies.erase(
        std::remove_if(enemies.begin(), enemies.end(),
            [](const std::unique_ptr<BaseEnemy>& e) { return e->health <= 0; }),
        enemies.end());
}

void Spawner::FixedUpdate(float dt, PlayerShip& player, ProjectileManager& proj) {
    for (auto& e : enemies) {
        e->FixedUpdate(dt, player, proj);
    }
}

void Spawner::Draw() const {
    if (showMarker) {
        for (const SpawnPoint& sp : spawnPoints) {
            DrawCircleLinesV(sp.pos, 20.0f, DARKGRAY);
        }
    }
    for (const auto& e : enemies) {
        e->Draw();
    }
}