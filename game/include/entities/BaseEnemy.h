#pragma once

#include <raylib.h>
#include <raymath.h>
#include <nlohmann/json.hpp>
#include <fstream>
#include "PlayerShip.h"
#include "entities/ProjectileManager.h"

using json = nlohmann::json;

struct BaseEnemy {
	std::string name;
	std::string splitInto;
	int health;
	int damage;
	int pointDrop;
	float accel;
	float drag;
	float turnSpeed;
	float maxSpeed;
	float bounceStrength;
	float radius;
	float angle;
	Vector2 vel;
	Vector2 moveDir;
	Vector2 pos;
	Color color;

	bool isInit = false;

	// bool operator==(const BaseEnemy&) const { };

	static std::unique_ptr<BaseEnemy> Create(Vector2 pos, std::string name);

	static void CollidePair(BaseEnemy& a, BaseEnemy& b);
	static void CollideEnemies(std::vector<BaseEnemy>& list);

	void Launch(Vector2 dir);

	void MoveDirInit();

	//for ship enemy and turret
	void LookAtPlayer(PlayerShip& player);

	//chaser goes after the player
	void ChasePlayer(PlayerShip& player);

	void FixedUpdate(float dt, PlayerShip& player, ProjectileManager& proj);

	//fixed update for the turrets so they can shoot
	//maybe a placeholder for now
	//maybe add to the normal FixedUpdate method
	void TurretFixedUpdate(float dt, ProjectileManager& proj);

	void Draw() const;

	void BounceBounds(Rectangle bounds);
	void BounceOff(Rectangle wall);

private:
	virtual void HandleEnemyMovement(float dt);

	//for ship enemy acceleration
	bool isThrusting;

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

inline void to_json(nlohmann::json& j, const Vector2& v) {
	j = { {"x", v.x}, {"y", v.y} };
}

inline void from_json(const nlohmann::json& j, Vector2& v) {
	j.at("x").get_to(v.x);
	j.at("y").get_to(v.y);
}

inline void to_json(nlohmann::json& j, const Color& c) {
	j = { {"r", c.r}, {"g", c.g}, {"b", c.b}, {"a", c.a} };
}

inline void from_json(const nlohmann::json& j, Color& c) {
	j.at("r").get_to(c.r);
	j.at("g").get_to(c.g);
	j.at("b").get_to(c.b);
	j.at("a").get_to(c.a);
}

//sends which value is set up at json file (like a setter)
inline void to_json(nlohmann::json& j, const BaseEnemy& e) {
	j = {
		{"name", e.name},
		{"health", e.health}, 
		{"damage", e.damage}, 
		{"pointDrop", e.pointDrop},
		{"accel", e.accel}, 
		{ "drag", e.drag }, 
		{ "turnSpeed", e.turnSpeed }, 
		{"maxSpeed", e.maxSpeed},
		{ "bounceStrength", e.bounceStrength }, 
		{"radius", e.radius}, 
		{"angle", e.angle},
		{ "vel", e.vel }, 
		{"moveDir", e.moveDir}, 
		{"pos", e.pos}, 
		{"color", e.color},
		{"splitInto", e.splitInto}
	};
}

//Gets the data listed from the json file (like a getter)
inline void from_json(const nlohmann::json& j, BaseEnemy& e) {
	j.at("name").get_to(e.name);
	j.at("health").get_to(e.health);
	j.at("damage").get_to(e.damage);
	j.at("pointDrop").get_to(e.pointDrop);
	j.at("accel").get_to(e.accel);
	j.at("drag").get_to(e.drag);
	j.at("turnSpeed").get_to(e.turnSpeed);
	j.at("maxSpeed").get_to(e.maxSpeed);
	j.at("bounceStrength").get_to(e.bounceStrength);
	j.at("radius").get_to(e.radius);
	j.at("angle").get_to(e.angle);
	j.at("vel").get_to(e.vel);
	j.at("moveDir").get_to(e.moveDir); 
	j.at("pos").get_to(e.pos);
	j.at("color").get_to(e.color);
	e.splitInto = j.value("splitInto", "");
}