#pragma once
#include "engine/components/Components.h"
#include "GameScript.h";

enum class BallStatus {
	Stopped,
	Preparing,
	Playing,
	Finished
};

class BallScript : public CScript {
	BallStatus   m_status;
	sf::Vector2f m_direction = { 0.0f, 0.0f };
	float        m_speed = 200.0f;
	float        m_prepareTime = 0.0f;
	float        m_elapsed = 0.0f;

public:
	BallScript(GameEngine* game, Entity* entity);

	void start (Side turn, float time = 1.0f);
	
	void update(float dt) override;

	void stop();

	void onCollide(Entity* collider) override;

};