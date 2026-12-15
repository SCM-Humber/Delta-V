#pragma once
#include <entities/BaseEnemy.h>
#include <entities/ShipEnemy.h>
#include <entities/TurretEnemy.h>
#include <raylib.h>
#include <raymath.h>
#include <memory>
#include <string>
#include <vector>

// batch of identical enemies inside a wave
// enemyName has to match a name in the json file exactly
struct SpawnGroup {
	std::string enemyName;
	int count = 1;
};

// a list of groups that get spawned one enemy at a time.
struct SpawnWave {
	std::vector<SpawnGroup> groups;
	float startDelay = 3.0f;      // seconds before the wave begins
	float spawnInterval = 0.5f;   // seconds between each enemy spawn
};

// A fixed location enemies can appear at.
struct SpawnPoint {
	Vector2 pos;
};

// A spawner sits at a fixed location in the scene, runs through its waves,
// and owns the enemies it spawns. Make one Spawner per location.
class Spawner {
public:
	Spawner() = default; // constructor

	explicit Spawner(Vector2 position);

	// Building the wave list
	Spawner& AddSpawnPoint(Vector2 position);
	Spawner& AddWave(SpawnWave wave);

	// Control
	void Start();   // begins wave 1 (restarts if already running)
	void Stop();    // stops spawning while existing enemies stay alive
	void Clear();   // removes every enemy this spawner owns

	void Update(float dt);
	void FixedUpdate(float dt, PlayerShip& player, ProjectileManager& proj);
	void Draw() const;

	// vector containing enemies values and spawn point locations
	std::vector<std::unique_ptr<BaseEnemy>>& Enemies() { return enemies; }
	const std::vector<SpawnPoint>& SpawnPoints() const { return spawnPoints; }

	// Status of the waves (can be used for hud)
	int  CurrentWaveNumber() const { return currentWave + 1; }   // 1-based
	int  WaveCount() const { return static_cast<int>(waves.size()); }
	int  EnemiesAlive() const { return static_cast<int>(enemies.size()); }
	bool IsFinished() const { return state == State::Finished; }
	bool IsRunning() const { return state != State::Idle && state != State::Finished; }

	int numEnemies() const { return enemies.size(); }

	bool showMarker = false;   // bool on if it should draw a small circle at the spawn location

private:

	enum class State { Idle, Delay, Spawning, Clearing, Finished };

	void BeginWave();
	void AdvanceWave();
	void SpawnOne(const std::string& enemyName);
	Vector2 RandomSpawnPos() const;
	Vector2 PickSpawnPos();
	void RemoveDead();

	std::vector<SpawnPoint> spawnPoints;
	std::vector<SpawnWave> waves;
	std::vector<std::unique_ptr<BaseEnemy>> enemies;

	// Names of every enemy still to spawn in the current wave, in order
	std::vector<std::string> spawnQueue;
	size_t nextToSpawn = 0;

	size_t spawnPosIndex = 0;

	State state = State::Idle;
	int currentWave = 0;
	float timer = 0.0f;
};