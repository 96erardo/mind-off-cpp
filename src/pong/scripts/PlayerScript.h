#pragma once
#include "engine/Entity.h"
#include "engine/GameEngine.h"
#include "engine/components/Components.h"

class PlayerScript : public CScript {
public:
	PlayerScript(GameEngine* game, Entity* entity);

	void update(float dt) override;
};