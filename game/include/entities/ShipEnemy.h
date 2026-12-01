#pragma once
#include "entities/BaseEnemy.h"

struct ShipEnemy : public BaseEnemy {

	//chaser goes after the player
	void ChasePlayer(PlayerShip& player);

	virtual void FixedUpdate(float dt, PlayerShip& player, ProjectileManager& proj) override;

	virtual void Draw() const override;
	
private:
	//for ship enemy acceleration
	bool isThrusting;
};