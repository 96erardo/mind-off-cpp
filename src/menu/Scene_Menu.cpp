#include "Scene_Menu.h"
#include "GameEngine.h"

Scene_Menu::Scene_Menu(GameEngine* g, const std::string& assets) {
	m_game = g;

	init(assets);
}

void Scene_Menu::doAction(const Action& action) {
	
};

void Scene_Menu::init(const std::string& assets) {
	auto entity = m_entities.addEntity("menu-item");

	sf::Vector2i pos(0, 0);
	sf::Vector2i vel(0, 0);
	int angle = 0;

	auto font = m_game->assets().getFont("DogicaBold");

	entity->addComponent<CTransform>(pos, vel, 0);
	entity->addComponent<CDrawable>(*font);

	entity->getComponent<CDrawable>().object<sf::Text>().setFillColor(sf::Color::Black);
	entity->getComponent<CDrawable>().object<sf::Text>().setCharacterSize(24);
	entity->getComponent<CDrawable>().object<sf::Text>().setString("Press Enter to Start");
}

void Scene_Menu::sMovement() {
	for (auto entity : m_entities.getEntities()) {
		if (entity->hasComponent<CTransform>()) {
			if (entity->hasComponent<CDrawable>()) {
				auto t = entity->getComponent<CTransform>();

				entity->getComponent<CDrawable>().object<sf::Text>().setPosition(sf::Vector2f(t.pos.x, t.pos.y));
			}
		}
	}
}

void Scene_Menu::sRender() {
	m_game->window().clear(sf::Color::White);

	for (auto entity : m_entities.getEntities()) {
		if (entity->hasComponent<CDrawable>()) {
			m_game->window().draw(entity->getComponent<CDrawable>().object<sf::Text>());
		}
	}

	m_game->window().display();
}

void Scene_Menu::update() {
	m_entities.update();

	sMovement();
	sRender();
}