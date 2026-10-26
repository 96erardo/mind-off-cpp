#include "Scene_Menu.h"
#include "engine/GameEngine.h"
#include "scripts/MenuScript.h"

Scene_Menu::Scene_Menu(GameEngine* g, const std::string& assets): m_sceneBuilder(assets, g, &m_entities, g->assets()) {
	m_game = g;

	init(assets);
}

void Scene_Menu::doAction(const Action& action) {
	set(action.name(), action.type() == "START");
};

void Scene_Menu::init(const std::string& assets) {
	registerBinding(sf::Keyboard::Key::Enter, "Enter");
	registerBinding(sf::Keyboard::Key::Space, "Enter");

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
			if (entity->hasComponent<CDrawable>()) {
				auto t = entity->getComponent<CTransform>();

				entity->getComponent<CDrawable>().setPosition(sf::Vector2f(t.pos.x, t.pos.y));
			}
		}
	}
}

void Scene_Menu::sRender(sf::RenderTarget& target) {
	target.clear(sf::Color::White);

	for (auto& entity : m_entities.getEntities()) {
		if (entity->hasComponent<CDrawable>()) {
			target.draw(entity->getComponent<CDrawable>());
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
