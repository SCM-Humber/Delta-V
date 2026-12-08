#pragma once
#include "entities/BaseEnemy.h"
#include "entities/ProjectileManager.h"
#include "entities/PlayerShip.h"

struct Turret : public BaseEnemy {

	bool operator==(const Turret&) const {};

	void LookAtPlayer(PlayerShip &s);

	void TurretFixedUpdate(float dt, ProjectileManager& proj);

	virtual void Draw() const override;

private:
	//to draw the turret's barrel
	float barrelLength = 200.0f;
	float barrelWidth = 100.0f;

	//for shooting at the player
	bool fireQueued = true;
	float fireCooldown = 0.0f;
	float fireRate = 3.0f; //shoot every set amount of seconds
	float bulletSpeed = 1000.0f;
	static const int maxShots = 5;
};