#pragma once
#include "engine/components/Components.h"
#include "engine/Entity.h"

enum class GameStatus {
	Preparing,
	Playing,
	Ended
};

class GameScript : public CScript {
	Entity*    m_controller;
	GameStatus m_status;
	int        m_lScore = 0;
	int        m_rScore = 0;
	

public:
	GameScript(GameEngine* g, Entity* controller);


	void update(float dt) override;

	void start();

	GameStatus status() const;
};