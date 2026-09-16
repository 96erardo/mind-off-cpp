#pragma once
#include "Scene.h"

class Scene_Menu : public Scene {
	int m_selected = 0;
	int m_numOptions = 0;

	void init(const std::string& path) override;
	void sRender() override;
	void sMovement();

public:
	Scene_Menu(GameEngine* game, const std::string& assets);

	void update() override;
	void doAction(const Action& action) override;
};