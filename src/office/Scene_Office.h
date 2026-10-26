#pragma once
#include <SFML/System.hpp>
#include "engine/Scene.h"
#include "engine/SceneBuilder.h"
#include "commands/CommandRunner.h";

class Scene_Office : public Scene {
	SceneBuilder m_sceneBuilder;

	void init(const std::string& config, const std::string& script);
	void sMovement();
	void sUpdate(float dt);
	void sRender(sf::RenderTarget& target) override;

	sf::Vector2f gridToMidPixel(Entity* entity, float gridX, float gridY);

public:
	Scene_Office(
		GameEngine* game, 
		const std::string& config,
		const std::string& script
	);
	
	void update(float dt) override;
	void render(sf::RenderTarget& target) override;
	void doAction(const Action& action) override;
};