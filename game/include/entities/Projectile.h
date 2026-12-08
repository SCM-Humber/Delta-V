#pragma once
#include <raylib.h>

enum class Faction { Player, Enemy };

struct Projectile {
    Vector2 pos{};
    Vector2 vel{};
    float radius = 10.0f;
    float life = 0.0f;   // seconds before removal
    int damage = 1;
    Faction faction = Faction::Player;
    Faction enemyFaction = Faction::Enemy;
    Color color = SKYBLUE;
    bool active = false;
};