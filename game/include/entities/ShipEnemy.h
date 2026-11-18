#pragma once
#include "entities/BaseEnemy.h"
#include "entities/ProjectileManager.h"

struct ShipEnemy : public BaseEnemy {

	bool hasProjectile;
	float enemyFireCooldown;
	float enemyFireRate;
	float enemyBulletSpeed;
	static int numOfShots;

	bool operator==(const ShipEnemy&) const { };
};

inline void to_json(nlohmann::json& j, const ShipEnemy& se) {
	j = {
		{"hasProjectile", se.hasProjectile}, 
		{"enemyFireCooldown", se.enemyFireCooldown},
		{"enemyFireRate", se.enemyFireRate}, 
		{"enemyBulletSpeed", se.enemyBulletSpeed},
		{"numOfShots", se.numOfShots}
	};
}

inline void from_json(const nlohmann::json& j, ShipEnemy& se) {
	j.at("hasProjectile").get_to(se.hasProjectile);
	j.at("enemyFireCooldown").get_to(se.enemyFireCooldown);
	j.at("enemyFireRate").get_to(se.enemyFireRate);
	j.at("enemyBulletSpeed").get_to(se.enemyBulletSpeed);
	j.at("numOfShots").get_to(se.numOfShots);
}