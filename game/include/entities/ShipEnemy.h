#pragma once
#include "entities/BaseEnemy.h"

struct ShipEnemy : public BaseEnemy {

	static std::unique_ptr<ShipEnemy> Create(Vector2 pos, std::string name);

	//chaser goes after the player
	void ChasePlayer(float dt, PlayerShip& player);

	virtual void FixedUpdate(float dt, PlayerShip& player, ProjectileManager& proj) override;

	virtual void Draw() const override;

private:
	//for ship enemy acceleration
	bool isThrusting = false;
	float stateTimer = 0.0f;
};