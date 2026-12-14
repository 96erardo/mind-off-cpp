#include <utility>
#include "SceneBuilder.h"
#include "GameEngine.h"
#include "menu/scripts/MenuScript.h"
#include "menu/scripts/WarningScript.h"
#include "menu/scripts/GameOverScript.h"
#include "office/scripts/OfficeScript.h"
#include "office/scripts/DialogScript.h"
#include "pong/scripts/PongScript.h"
#include "pong/scripts/SlideScript.h"
#include "pong/scripts/GameScript.h"
#include "pong/scripts/PlayerScript.h"
#include "pong/scripts/CPUScript.h"
#include "pong/scripts/BallScript.h"

SceneBuilder::SceneBuilder(const std::string& sceneFile, GameEngine* game, Scene* scene): m_game(game), m_scene(scene) {
	m_config = YAML::LoadFile(sceneFile);

	build();
}

void SceneBuilder::build() {
	for (const YAML::Node& e : m_config["entities"]) {
		Entity* entity = m_scene->addEntity(
			e["tag"].as<std::string>(),
			e["name"].as<std::string>(),
			true
		);

		if (e["visible"].IsDefined()) {
			entity->setVisible(e["visible"].as<bool>());
		}
		else {
			entity->setVisible(true);
		}

		if (e["transform"].IsDefined()) {
			const YAML::Node transform = e["transform"];

			if (transform["grid"].IsDefined()) {
				auto component = entity->addComponent<CTransform>(
					gridToPixel(
						transform["grid"]["size"].as<int>(),
						transform["grid"]["x"].as<int>(),
						transform["grid"]["y"].as<int>()
					),
					sf::Vector2(0.0f, 0.0f),
					transform["angle"].as<int>()
				);
			}
			else {
				auto component = entity->addComponent<CTransform>(
					sf::Vector2f(transform["position"][0].as<float>(), transform["position"][1].as<float>()),
					sf::Vector2f(0.0f, 0.0f),
					transform["angle"].as<int>()
				);
			}
		}
		if (e["bounding_box"].IsDefined()) {
			const YAML::Node box = e["bounding_box"];
			bool fixed = box["fixed"].IsDefined() ? box["fixed"].as<bool>() : false;
			bool area = box["area"].IsDefined() ? box["area"].as<bool>() : false;

			auto& component = entity->addComponent<CBoundingBox>(
				box["width"].as<float>(),
				box["height"].as<float>(),
				fixed,
				area
			);
		}
		if (e["rectangle"].IsDefined()) {
			const YAML::Node rect = e["rectangle"];

			auto& component = entity->addComponent<CRectangle>(
				sf::Vector2f(
					rect["width"].as<float>(),
					rect["height"].as<float>()
				)
			);

			component.setFillColor(
				sf::Color(
					rect["color"][0].as<std::uint8_t>(),
					rect["color"][1].as<std::uint8_t>(),
					rect["color"][2].as<std::uint8_t>(),
					rect["color"][3].as<std::uint8_t>()
				)
			);

			if (entity->hasComponent<CTransform>()) {
				component.setPosition(entity->getComponent<CTransform>().pos);
			}
		}
		if (e["text"].IsDefined()) {
			const YAML::Node text = e["text"];
			
			entity->addComponent<CText>(
				*m_game->assets().getFont(text["font"].as<std::string>())
			);

			entity->getComponent<CText>().setCharacterSize(text["size"].as<int>());
			entity->getComponent<CText>().setString(text["value"].as<std::string>());
			
			if (text["line_spacing"].IsDefined()) {
				entity->getComponent<CText>().setLineSpacing(text["line_spacing"].as<float>());
			}
			
			entity->getComponent<CText>().setFillColor(
				sf::Color(
					text["color"][0].as<std::uint8_t>(),
					text["color"][1].as<std::uint8_t>(),
					text["color"][2].as<std::uint8_t>(),
					text["color"][3].as<std::uint8_t>()
				)
			);

			if (entity->hasComponent<CTransform>()) {
				entity->getComponent<CText>().setPosition(sf::Vector2f(entity->getComponent<CTransform>().pos));
			}
		}
		if (e["sprite"].IsDefined()) {
			const std::string texName = e["sprite"]["texture"].as<std::string>();
			float scale = e["sprite"]["scale"].IsDefined() ? e["sprite"]["scale"].as<float>() : 1.0f;
			
			sf::Vector2i position{
				e["sprite"]["config"]["x"].as<int>(),
				e["sprite"]["config"]["y"].as<int>()
			};

			sf::Vector2i rect{
				e["sprite"]["config"]["width"].as<int>(),
				e["sprite"]["config"]["height"].as<int>()
			};

			entity->addComponent<CSprite>(
				*m_game->assets().getTexture(texName),
				sf::IntRect(position, rect)
			);

			if (entity->hasComponent<CTransform>()) {
				entity->getComponent<CSprite>().setPosition(entity->getComponent<CTransform>().pos);
			}

			entity->getComponent<CSprite>().setScale(sf::Vector2f(scale, scale));
		}
		if (e["animated_sprite"].IsDefined()) {
			const std::string texName = e["animated_sprite"]["texture"].as<std::string>();
			AnimMap animations;

			for (const auto& animation : e["animated_sprite"]["animations"]) {				
				animations.insert_or_assign(
					animation.first.as<std::string>(),
					animation.second.as<std::vector<int>>()
				);
			}

			auto component = entity->addComponent<CAnimSprite>(
				*m_game->assets().getTexture(texName),
				e["animated_sprite"]["gridSize"].as<int>(),
				e["animated_sprite"]["columns"].as<int>(),
				e["animated_sprite"]["rows"].as<int>(),
				e["animated_sprite"]["duration"].as<size_t>(),
				animations
			);

			if (entity->hasComponent<CTransform>()) {
				entity->getComponent<CAnimSprite>().setPosition(entity->getComponent<CTransform>().pos);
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
		Entity* children = m_scene->getEntity(e["name"].as<std::string>());
		Entity* parent = m_scene->getEntity(parentName);

		children->setParent(parent);
		parent->addChildren(children);
	}

	for (const YAML::Node& e : m_config["entities"]) {
		if (e["script"].IsDefined()) {
			Entity* entity = m_scene->getEntity(e["name"].as<std::string>());
			const std::string name = e["script"]["name"].as<std::string>();

			if (name == "MenuScript") {
				entity->addComponent<MenuScript>(m_game, entity);
			}
			else if (name == "OfficeScript") {
				const std::string commands = e["script"]["params"][0].as<std::string>();

				entity->addComponent<OfficeScript>(m_game, entity, m_scene, commands);
			}
			else if (name == "DialogScript") {
				entity->addComponent<DialogScript>(m_game, entity);
			}
			else if (name == "PongScript") {
				const std::string commands = e["script"]["params"][0].as<std::string>();

				entity->addComponent<PongScript>(m_game, entity, m_scene, commands);
			}
			else if (name == "SlideScript") {
				entity->addComponent<SlideScript>(m_game, entity);
			}
			else if (name == "GameScript") {
				entity->addComponent<GameScript>(m_game, entity);
			}
			else if (name == "PlayerScript") {
				entity->addComponent<PlayerScript>(m_game, entity);
			}
			else if (name == "CPUScript") {
				entity->addComponent<CPUScript>(
					m_game,
					entity,
					m_scene->getEntity("Ball")
				);
			}
			else if (name == "BallScript") {
				entity->addComponent<BallScript>(
					m_game,
					entity
				);
			}
			else if (name == "GameOverScript") {
				entity->addComponent<GameOverScript>(
					m_game,
					entity
				);
			}
			else if (name == "WarningScript") {
				entity->addComponent<WarningScript>(
					m_game,
					entity
				);
			}
		}
	}
}

sf::Vector2f SceneBuilder::gridToPixel(int gridSize, int gridX, int gridY) const {
	sf::Vector2u windowSize = m_game->window().getSize();

	return  sf::Vector2f(
		gridSize * gridX,
		windowSize.y - (gridSize * gridY)
	);
}
