#pragma once
#include <yaml-cpp/yaml.h>
#include "EntityManager.h"
#include "Assets.h"

class SceneBuilder {
	YAML::Node     m_config;
	EntityManager* m_entityManager;
	Assets         m_assetsManager;

	void build();

public:
	SceneBuilder(const std::string& sceneFile, EntityManager* entityManager, Assets& assetsManager);
};