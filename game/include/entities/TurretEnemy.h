#pragma once
#include "entities/BaseEnemy.h"
#include "core/Timer.h"

struct TurretEnemy : public BaseEnemy {

	static std::unique_ptr<TurretEnemy> Create(Vector2 pos, std::string name);

	//fixed update for the turrets so they can shoot
	virtual void FixedUpdate(float dt, PlayerShip& player, ProjectileManager& proj) override;

	virtual void Draw() const override;

private:
	//to draw the turret's barrel
	float barrelLength = 200.0f;
	float barrelWidth = 100.0f;

	//for turret shooting at the player
	bool fireQueued = true;
	float fireCooldown = 0.0f;
	float fireRate = 3.0f; //shoot every set amount of seconds
	float bulletSpeed = 1000.0f;
	static const int maxShots = 5;
};