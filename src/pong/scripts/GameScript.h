#pragma once
#include "engine/components/Components.h"
#include "engine/Entity.h"

enum class GameStatus {
	Preparing,
	Playing,
	Ended
};

class GameScript : public CScript {
	GameStatus m_status;
	int        m_lScore = 0;
	int        m_rScore = 0;
	

public:
	GameScript(GameEngine* game, Entity* entity);


	void update(float dt) override;

	void start();

	GameStatus status() const;
};