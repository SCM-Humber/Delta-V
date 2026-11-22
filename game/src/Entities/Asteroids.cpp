#include "entities/Asteroids.h"

void Asteroids::MoveDirInit() {
	if (isInit) return;

	float randomAngle = static_cast<float>(GetRandomValue(0, 628)) / 100.0f;

	// Choose an initial speed (e.g., half of maxSpeed)
	float startSpeed = maxSpeed;

	// Setting initial velocity 
	vel.x = cosf(randomAngle) * startSpeed;
	vel.y = sinf(randomAngle) * startSpeed;

	isInit = true;
}

void Asteroids::Draw() const {
	DrawCircleV(pos, radius, color);
}
