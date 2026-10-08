#pragma once
#include "engine/components/Components.h"

class MenuScript : public CScript {
	public:
	MenuScript(GameEngine* game) : CScript(game) {}

	void update(float dt) override;
};
