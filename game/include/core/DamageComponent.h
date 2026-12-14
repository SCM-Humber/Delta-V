#pragma once
#include <vector>
#include "entities/PlayerShip.h"
#include "entities/BaseEnemy.h"
#include "entities/Projectile.h"
#include "entities/ProjectileManager.h"

namespace Damage {
    // True if any enemy overlaps the (living) ship.
    bool ShipHitByEnemy(const PlayerShip& ship, const std::vector<BaseEnemy>& enemies);
    bool ShipHitByEnemy(const PlayerShip& ship, const std::vector<std::unique_ptr<BaseEnemy>>& enemies);
    bool ShipHitByEnemyProj(const PlayerShip& ship, ProjectileManager& projectiles);

    // Player shots vs enemies. Hit enemies are removed from 'enemies', and anything with
    // a splitInto gets replaced by two fragments built from 'templates'.
    void ResolvePlayerShots(ProjectileManager& projectiles,
        std::vector<BaseEnemy>& enemies,
        const std::vector<BaseEnemy>& templates);
    void ResolvePlayerShots(ProjectileManager& projectiles, 
        std::vector<std::unique_ptr<BaseEnemy>>& enemies);
}