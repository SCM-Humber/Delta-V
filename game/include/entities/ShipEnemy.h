#pragma once
#include "entities/BaseEnemy.h"
#include "entities/ProjectileManager.h"

struct ShipEnemy : public BaseEnemy {

	bool operator==(const ShipEnemy&) const { };

	void ChasePlayer(PlayerShip &s);

	virtual void Draw() const override;

private:
	bool isThrusting;
};