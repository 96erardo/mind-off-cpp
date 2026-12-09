#pragma once
#include "engine/Entity.h"
#include "engine/components/Components.h"
#include "engine/GameEngine.h"

class CPUScript : public CScript {
	Entity* m_paddle;
	Entity* m_ball;

	float   m_speed;
	float   m_height;
public:
	CPUScript(GameEngine* g, Entity* paddle, Entity* ball);

	void update(float dt) override;
};