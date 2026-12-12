#pragma once
#include "engine/components/Components.h"
#include "engine/Entity.h"

enum class GameStatus {
	Preparing,
	Playing,
	Won,
	Lost
};

enum class Side {
	Left,
	Right
};

class GameScript : public CScript {
	GameStatus m_status;
	Side       m_turn = Side::Left;
	int        m_lScore = 10;
	int        m_rScore = 9;
	int        m_serves = 1;
	int        m_servesPerPlayer = 2;
public:
	GameScript(GameEngine* game, Entity* entity);


	void update(float dt) override;

	void start();

	void score(Side side);

	void computeNext();

	void handlePoint();

	GameStatus status() const;
};