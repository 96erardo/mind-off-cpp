#pragma once
#include <SFML/System.hpp>
#include "Scene.h"
#include "Entity.h"

class Scene_Office : public Scene {
	std::map<std::string, Entity*> m_characters;

	void init(const std::string& config) override;
	void sMovement();
	void sRender(sf::RenderTarget& target) override;

	void setGridPositionToPixel(Entity* entity, int gridX, int gridY);

public:
	Scene_Office(GameEngine* game, const std::string& config);
	
	void update() override;
	void render(sf::RenderTarget& target) override;
	void doAction(const Action& action) override;
};