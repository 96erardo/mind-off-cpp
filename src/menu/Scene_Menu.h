#pragma once
#include "engine/Scene.h"
#include "engine/SceneBuilder.h"

class Scene_Menu : public Scene {
	int          m_selected = 0;
	int          m_numOptions = 0;
	SceneBuilder m_sceneBuilder;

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