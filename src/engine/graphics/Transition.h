#pragma once
#include <SFML/Graphics.hpp>
#include "engine/Scene.h"

class Transition {
	 enum Status {
		Idle,
		Started,
		Finished
	};

	Status            m_status = Transition::Status::Idle;
protected:
	sf::RenderTexture m_firstFrame;
	sf::RenderTexture m_lastFrame;

public:
	void init(const sf::RenderWindow& window, Scene* currentScene, Scene* nextScene);
	void start();
	void end();

	bool started();
	bool finished();

	virtual void update(float dt)  = 0;
	virtual void render(sf::RenderWindow& window) = 0;

	virtual ~Transition() = default;
};