#pragma once
#include "engine/Entity.h"
#include "engine/GameEngine.h"
#include "engine/components/Components.h"

class CPUScript : public CScript {
	Entity* m_ball;

	float   m_speed;
	float   m_height;
public:
	CPUScript(GameEngine* game, Entity* entity, Entity* ball);

	void update(float dt) override;
};