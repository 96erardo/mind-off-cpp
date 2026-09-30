#pragma once
#include <SFML/System.hpp>
#include "Scene.h"
#include "Entity.h"
#include "../commands/CommandRunner.h";

class Scene_Office : public Scene {
	std::map<std::string, Entity*> m_characters;
	CommandRunner                  m_commandRunner;

	void init(const std::string& config) override;
	void sMovement();
	void sRender(sf::RenderTarget& target) override;

	sf::Vector2f gridToMidPixel(Entity* entity, int gridX, int gridY);

public:
	Scene_Office(
		GameEngine* game, 
		const std::string& sprites,
		const std::string& script
	);
	
	void update(float dt) override;
	void render(sf::RenderTarget& target) override;
	void doAction(const Action& action) override;
};