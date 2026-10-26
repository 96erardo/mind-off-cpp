#pragma once
#include <yaml-cpp/yaml.h>
#include "EntityManager.h"
#include "Assets.h"

class GameEngine;

class SceneBuilder {
	YAML::Node     m_config;
	EntityManager* m_entityManager;
	GameEngine*    m_game;
	Assets         m_assetsManager;

	void build();

public:
	SceneBuilder(
		const std::string& sceneFile,
		GameEngine*    game,
		EntityManager* entityManager, 
		Assets& assetsManager
	);
};