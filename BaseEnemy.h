#pragma once
#include <raymath.h>
#include <raylib.h>

class BaseEnemy {
private:
	int health;
	int damage;
	int pointDrop;
	float thrustAccel;
	float turnSpeed;
	float bounceStrength;
	Vector2 vel;
	Vector2 moveDir;
	Vector2 pos;
	Color color;

public:
	BaseEnemy() {
		health = 1;
		damage = 1;
		thrustAccel = 1.0f;
		turnSpeed = 1.0f;
		bounceStrength = 1.0f;
		vel.x = 0.0f;
		vel.y = 0.0f;
		moveDir.x = 0.0f;
		moveDir.y = 0.0f;
		pos.x = 0.0f;
		pos.y = 0.0f;
		color = WHITE;
	}

	BaseEnemy(int health_, int damage_, float thrustAccel_, float turnSpeed_, float bounceStrength_,
		Vector2 vel_, Vector2 moveDir_, Vector2 pos_, Color color_) {
		health = health_;
		damage = damage_;
		thrustAccel = thrustAccel_;
		turnSpeed = turnSpeed_;
		bounceStrength = bounceStrength_;
		vel = vel_;
		moveDir = moveDir_;
		pos = pos_;
		color = color_;
	}

	virtual ~BaseEnemy() = default;

	void setHealth(int health_) { health = health_; }
	int getHealth() const { return health; }
	void setDamage(int damage_) { damage = damage_; }
	int getDamage() const { return damage; }
	void setThrustAccel(float thrustAccel_) { thrustAccel = thrustAccel_; }
	float getThrustAccel() const { return thrustAccel; }
	void setTurnSpeed(float turnSpeed_) { turnSpeed = turnSpeed_; }
	float getTurnSpeed() const { return turnSpeed; }
	void setBounce(float bounceStrength_) { bounceStrength = bounceStrength_; }





};