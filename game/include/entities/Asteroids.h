#pragma once

#include "entities/BaseEnemy.h"

struct Asteroids : public BaseEnemy {

	bool operator==(const Asteroids&) const { };

	virtual void MoveDirInit() override;

	virtual void Draw() const override;

private:
	bool isInit = false;
};