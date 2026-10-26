#include "SceneBuilder.h"
#include "GameEngine.h"
#include "menu/scripts/MenuScript.h"
#include "office/scripts/OfficeScript.h"

SceneBuilder::SceneBuilder(const std::string& sceneFile, GameEngine* game, EntityManager* entityManager, Assets& assetsManager): m_game(game), m_entityManager(entityManager), m_assetsManager(assetsManager) {
	m_config = YAML::LoadFile(sceneFile);

	build();
}

void SceneBuilder::build() {
	for (const YAML::Node& e : m_config["entities"]) {
		Entity* entity = m_entityManager->addEntity(
			e["name"].as<std::string>(),
			e["tag"].as<std::string>()
		);

		std::cout << e["name"].as<std::string>() << " " << e["tag"].as<std::string>() << std::endl;

		if (e["transform"].IsDefined()) {
			const YAML::Node transform = e["transform"];

			auto component = entity->addComponent<CTransform>(
				sf::Vector2f(transform["position"][0].as<float>(), transform["position"][1].as<float>()),
				sf::Vector2f(0.0f, 0.0f),
				transform["angle"].as<int>()
			);
		}		
		if (e["text"].IsDefined()) {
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
		if (e["script"].IsDefined()) {
			const std::string name = e["script"]["name"].as<std::string>();

			if (name == "MenuScript") {
				entity->addComponent<MenuScript>(m_game);
			}
		}
		if (e["tile_layer"].IsDefined()) {
			const std::string texName = e["tile_layer"]["texture"].as<std::string>();
			std::shared_ptr<sf::Texture> texture = m_game->assets().getTexture(texName);
			std::vector<int> tiles = e["tile_layer"]["tiles"].as<std::vector<int>>();
			unsigned int tileSize = e["tile_layer"]["tile_size"].as<unsigned int>();
			unsigned int width = e["tile_layer"]["width"].as<unsigned int>();
			unsigned int height = e["tile_layer"]["height"].as<unsigned int>();

			auto& layer = entity->addComponent<CTileMap>();

			bool success = layer.load(
				*texture,
				sf::Vector2u{ tileSize,tileSize },
				tiles.data(),
				width,
				height
			);
		}
	}

	for (const YAML::Node& e : m_config["entities"]) {
		if (e["name"].as<std::string>() == "Root") {
			continue;
		}

		std::string parentName = e["parent"].IsDefined() ? e["parent"].as<std::string>() : "Root";
		Entity* children = m_entityManager->find(e["name"].as<std::string>());
		Entity* parent = m_entityManager->find(parentName);

		children->setParent(parent);
		parent->addChildren(children);
	}
}