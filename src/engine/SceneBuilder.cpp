#include "SceneBuilder.h"

SceneBuilder::SceneBuilder(const std::string& sceneFile, EntityManager* entityManager, Assets& assetsManager): m_entityManager(entityManager), m_assetsManager(assetsManager) {
	m_config = YAML::LoadFile(sceneFile);

	build();
}

void SceneBuilder::build() {
	for (const YAML::Node& e : m_config["entities"]) {
		Entity* entity = m_entityManager->addEntity(
			e["name"].as<std::string>(),
			e["tag"].as<std::string>()
		);

		if (e["transform"].IsDefined()) {
			const YAML::Node transform = e["transform"];

			auto component = entity->addComponent<CTransform>(
				sf::Vector2f(transform["position"][0].as<float>(), transform["position"][1].as<float>()),
				sf::Vector2f(0.0f, 0.0f),
				transform["angle"].as<int>()
			);
		}		
		if (e["text"]) {
			const YAML::Node text = e["text"];
			
			auto component = entity->addComponent<CText>(
				*m_assetsManager.getFont(text["font"].as<std::string>())
			);

			component.text().setPosition(
				sf::Vector2f(text["position"][0].as<float>(), text["position"][1].as<float>())
			);

			entity->getComponent<CText>().text().setCharacterSize(text["size"].as<int>());
			entity->getComponent<CText>().text().setString(text["value"].as<std::string>());
			
			entity->getComponent<CText>().text().setFillColor(
				sf::Color(
					text["color"][0].as<std::uint8_t>(),
					text["color"][1].as<std::uint8_t>(),
					text["color"][2].as<std::uint8_t>(),
					text["color"][3].as<std::uint8_t>()
				)
			);
		}
	}
}