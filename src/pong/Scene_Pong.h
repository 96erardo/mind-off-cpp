#pragma once
#include "engine/Scene.h"
#include "engine/SceneBuilder.h"
#include "commands/CommandRunner.h";

class Scene_Pong : public Scene {
	SceneBuilder m_sceneBuilder;

	void init();
	void sUpdate(float dt);
	void sMovement(float dt);
	void sCollision();
	void sAnimation();
	void sRender(sf::RenderTarget& target) override;

public:
	Scene_Pong(
		GameEngine* game,
		const std::string& specFile
	);

	void update(float dt) override;
	void render(sf::RenderTarget& target) override;
	void doAction(const Action& action) override;
};