#pragma once
#include "engine/Scene.h"

class Scene_Menu : public Scene {
	int m_selected = 0;
	int m_numOptions = 0;

	void init(const std::string& path);
	void sRender(sf::RenderTarget& target) override;
	void sMovement();
	void sUpdate(float dt);

public:
	Scene_Menu(GameEngine* game, const std::string& assets);

	void update(float dt) override;
	void render(sf::RenderTarget& target) override;
	void doAction(const Action& action) override;
};