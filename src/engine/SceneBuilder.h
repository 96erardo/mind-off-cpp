#pragma once
#include <yaml-cpp/yaml.h>
#include "EntityManager.h"
#include "Assets.h"

class GameEngine;
class Scene;

class SceneBuilder {
	YAML::Node     m_config;
	GameEngine*    m_game;
	Scene*         m_scene;

	void build();

public:
	SceneBuilder(
		const std::string& sceneFile,
		GameEngine*    game,
		Scene* scene
	);
};