#pragma once
#include <raylib.h>

class PlayerShip {
public:
	void Init(Vector2 startPos);

	//'Bounds' is the level boarder
	void FixedUpdate(float deltaT);

	void Draw() const;

	Vector2 GetPos() const {return pos;}
	Vector2 GetVel() const {return vel;}
	float   GetRad() const {return radius;}

	//Bounce off the inside of level bounds
	void BounceBounds(Rectangle bounds);

	// Bounce off the outside of a box (used for obstacles)
	void BounceOff(Rectangle wall);


private:
	float thrustAccel = 600.0f;
	float turnSpeed = 4.0f;  //radians/sec  
	float drag = 0.15f;
	float bounceStrength = 0.80f; // 1 = perfect bounce
	float maxSpeed = 900.0f;
	Color color = YELLOW;

	void HandleInput(float deltaT);

	Vector2 pos = { 0, 0 };
	Vector2 vel = { 0, 0 };
	float   angle = 0.0f;   // radians, 0 = facing up
	float   radius = 30.0f;
	bool    thrusting = false;
};