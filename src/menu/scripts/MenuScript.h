#pragma once
#include "engine/components/Components.h"

class MenuScript : public CScript {
public:
	MenuScript(GameEngine* game, Entity* e);

	void update(float dt) override;
};
