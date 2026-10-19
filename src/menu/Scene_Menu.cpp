#include "Scene_Menu.h"
#include "engine/GameEngine.h"
#include "scripts/MenuScript.h"

Scene_Menu::Scene_Menu(GameEngine* g, const std::string& assets): m_sceneBuilder(assets, &m_entities, g->assets()) {
	m_game = g;

	init(assets);
}

void Scene_Menu::doAction(const Action& action) {
	set(action.name(), action.type() == "START");
};

void Scene_Menu::init(const std::string& assets) {
	registerBinding(sf::Keyboard::Key::Enter, "Enter");
	registerBinding(sf::Keyboard::Key::Space, "Enter");

	//auto entity = m_entities.addEntity("menu-item");

	//sf::Vector2f pos(0.0f, 0.0f);
	//sf::Vector2f vel(0.0f, 0.0f);
	//int angle = 0;

	//auto font = m_game->assets().getFont("DogicaBold");

	//entity->addComponent<MenuScript>(m_game);
	//entity->addComponent<CTransform>(pos, vel, 0);
	//entity->addComponent<CText>(*font);

	//entity->getComponent<CText>().text().setPosition(sf::Vector2f(pos.x, pos.y));
	//entity->getComponent<CText>().text().setFillColor(sf::Color::Black);
	//entity->getComponent<CText>().text().setCharacterSize(24);
	//entity->getComponent<CText>().text().setString("Press Enter to Start");

	m_entities.update();
}

void Scene_Menu::sUpdate(float dt) {
	for (auto& entity : m_entities.getEntities()) {
		if (entity->hasComponent<MenuScript>()) {
			entity->getComponent<MenuScript>().update(dt);
		}
	}
}

void Scene_Menu::sMovement() {
	for (auto& entity : m_entities.getEntities()) {
		if (entity->hasComponent<CTransform>()) {
			if (entity->hasComponent<CText>()) {
				auto t = entity->getComponent<CTransform>();

				entity->getComponent<CText>().text().setPosition(sf::Vector2f(t.pos.x, t.pos.y));
			}
		}
	}
}

void Scene_Menu::sRender(sf::RenderTarget& target) {
	target.clear(sf::Color::White);

	for (auto& entity : m_entities.getEntities()) {
		if (entity->hasComponent<CText>()) {
			target.draw(entity->getComponent<CText>().text());
		}
	}
}

void Scene_Menu::update(float dt) {
	m_entities.update();

	sUpdate(dt);
	sMovement();
}

void Scene_Menu::render(sf::RenderTarget& target) {
	sRender(target);
}
