#pragma once
#include "components/Components.h"

class MenuScript : public CScript {
	public:
	MenuScript(GameEngine* game) : CScript(game) {}

	void update() override;
};
