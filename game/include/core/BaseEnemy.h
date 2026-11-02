#pragma once
#include <raymath.h>
#include <raylib.h>
#include <nlohmann/json.hpp>

struct BaseEnemy {
	std::string name;
	int health;
	int damage;
	int pointDrop;
	float accel;
	float turnSpeed;
	float bounceStrength;
	Vector2 vel;
	Vector2 moveDir;
	Vector2 pos;
	Color color;

	bool operator==(const BaseEnemy& other) const {
		return name == other.name &&
			health == other.health &&
			damage == other.damage &&
			pointDrop == other.pointDrop &&
			accel == other.accel &&
			turnSpeed == other.turnSpeed &&
			bounceStrength == other.bounceStrength &&
			vel.x == other.vel.x && vel.y == other.vel.y &&
			moveDir.x == other.moveDir.x && moveDir.y == other.moveDir.y &&
			pos.x == other.pos.x && pos.y == other.pos.y &&
			color.r == other.color.r && color.g == other.color.g && color.b == other.color.b &&
			color.a == other.color.a;
	}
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

inline void to_json(nlohmann::json& j, const BaseEnemy& e) {
	j = {
		{"name", e.name}, {"health", e.health}, {"damage", e.damage}, {"pointDrop", e.pointDrop},
		{"accel", e.accel}, {"turnSpeed", e.turnSpeed}, {"bounceStrength", e.bounceStrength},
		{"vel", e.vel}, {"moveDir", e.moveDir}, {"pos", e.pos}, {"color", e.color} 
	};
}

inline void from_json(const nlohmann::json& j, BaseEnemy& e) {
	j.at("name").get_to(e.name);
	j.at("health").get_to(e.health);
	j.at("damage").get_to(e.damage);
	j.at("pointDrop").get_to(e.pointDrop);
	j.at("accel").get_to(e.accel);
	j.at("turnSpeed").get_to(e.turnSpeed);
	j.at("bounceStrength").get_to(e.bounceStrength);
	j.at("vel").get_to(e.vel);
	j.at("moveDir").get_to(e.moveDir);
	j.at("pos").get_to(e.pos);
	j.at("color").get_to(e.color);
}