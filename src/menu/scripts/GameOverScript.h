#pragma once
#include "engine/components/Components.h"

class GameOverScript : public CScript {
public:
	GameOverScript(GameEngine* game, Entity* entity);

	void update(float dt) override;
};