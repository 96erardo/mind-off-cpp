#pragma once
#include "engine/components/Components.h"

class WarningScript : public CScript {
public:
	WarningScript(GameEngine* game, Entity* entity);

	void update(float dt) override;
};