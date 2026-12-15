#pragma once
#include <raylib.h>
#include "core/InputHandler.h"
#include "entities/ProjectileManager.h"
#include <core/SoundManager.h>

class PlayerShip {
public:
	~PlayerShip() { sounds.unloadSounds(); }

	void Init(Vector2 startPos);

	void Kill();

	bool IsAlive() const { return alive; }

	void Update();

	void FixedUpdate(float dt, ProjectileManager& proj);

	void Draw() const;

	Vector2 GetPos() const { return pos; }
	Vector2 GetVel() const { return vel; }
	float   GetRad() const { return radius; }

	void SetPos(Vector2 _pos) { pos = _pos; }
	void SetVel(Vector2 _vel) { vel = _vel; }
	void SetAngle(float _angle) { angle = _angle; };
	void SetMaxShots(int s) { maxShots = s; }

	// ounce off the inside of level bounds
	void BounceBounds(Rectangle bounds);

	// Bounce off the outside of a box (used for obstacles)
	void BounceOff(Rectangle wall);


private:
	float thrustAccel = 900.0f; //was 600.0f
	float turnSpeed = 4.0f;  //radians/sec  
	float drag = 0.15f;
	float bounceStrength = 0.80f; // 1 = perfect bounce
	float maxSpeed = 900.0f;
	Color color = WHITE;

	bool alive = true;

	void HandleInput(float deltaT);

	Vector2 pos = { 0, 0 };
	Vector2 vel = { 0, 0 };

	bool  fireQueued = false;
	float fireCooldown = 0.0f;
	float fireRate = 0.0f;        // seconds between shots
	float bulletSpeed = 1500.0f;
	int maxShots = 5;

	float angle = 0.0f;   // radians, 0 = facing up
	float radius = 30.0f;
	bool thrusting = false;

	InputHandler input;

	SoundManager sounds;
};