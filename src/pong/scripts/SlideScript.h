#pragma once
#include "engine/Entity.h"
#include "engine/GameEngine.h"
#include "engine/components/Components.h"
#include "engine/Entity.h"

enum class SlideStatus {
	Opening,
	Closing,
	Closed,
	Open
};

class SlideScript : public CScript {
	SlideStatus   m_status;
	sf::FloatRect m_imgSize;
	float         m_duration;

public:
	SlideScript(GameEngine* game, Entity* entity);

	SlideStatus status() const;

	void update(float dt) override;

	void open(const std::string& textureName, float duration);
	void close(float duration);
};