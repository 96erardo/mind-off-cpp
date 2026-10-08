#pragma once
#include "engine/graphics/Transition.h";

class Fade : public Transition {
	float m_duration  = 0;
	float m_elapsed   = 0;
	float m_progress  = 0;
	int m_opacity     = 0;
	sf::RectangleShape m_rect;

public:
	Fade(float duration = 1.0f);

	void update(float dt) override;
	void render(sf::RenderWindow& window) override;
};