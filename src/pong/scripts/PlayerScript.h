#pragma once
#include "engine/components/Components.h"
#include "engine/Entity.h"

class PlayerScript : public CScript {
	Entity* m_paddle;

public:
	PlayerScript(GameEngine* g, Entity* paddle);

	void update(float dt) override;
};