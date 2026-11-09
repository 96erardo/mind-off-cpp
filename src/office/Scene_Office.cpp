#include <fstream>
#include "engine/GameEngine.h"
#include "Scene_Office.h"
#include "scripts/OfficeScript.h"

Scene_Office::Scene_Office(
    GameEngine* game, 
    const std::string& specFile
): m_sceneBuilder(specFile, game, this) {
    m_game = game;

    init();
};

void Scene_Office::init() {
    registerBinding(sf::Keyboard::Key::Enter, "Enter");
    registerBinding(sf::Keyboard::Key::Space, "Enter");
}

void Scene_Office::doAction(const Action& action) {
    set(action.name(), action.type() == "START");
};

sf::Vector2f Scene_Office::gridToMidPixel(Entity* entity, float gridX, float gridY) {
	auto animation = entity->getComponent<CAnimation>();
	sf::Vector2i size = animation.animation.getSize();
    sf::Vector2u wSize = m_game->window().getSize();    

    return  sf::Vector2f(
        (gridX * 16.0f) + (size.x / 2.0f),
        wSize.y - (size.y / 2.0f) - (gridY * 16.0f)
    );
}

void Scene_Office::sUpdate(float dt) {
    for (auto& entity : m_entities.getEntities()) {
        if (entity->hasComponent<CScript>()) {
            entity->getComponent<CScript>().update(dt);
        }
    }
}


void Scene_Office::sMovement() {
    for (auto& entity : m_entities.getEntities()) {
        if (entity->hasComponent<CTransform>()) {
            if (entity->hasComponent<CDrawable>()) {
                entity->getComponent<CDrawable>().setPosition(
                    entity->getComponent<CTransform>().pos
                );
            }
        }
    }
}

void Scene_Office::sAnimation() {
    for (auto& entity : m_entities.getEntities()) {
        if (entity->hasComponent<CAnimSprite>()) {
            entity->getComponent<CAnimSprite>().update();
        }
    }
}

void Scene_Office::sRender(sf::RenderTarget& target) {
    target.clear(sf::Color::White);

    for (auto& entity : m_entities.getEntities()) {
        if (entity->hasComponent<CDrawable>() && entity->isVisible()) {
            target.draw(entity->getComponent<CDrawable>());
        }
    }
}

void Scene_Office::update(float dt) {
    m_entities.update();
    
    sUpdate(dt);
    sMovement();
    sAnimation();
}

void Scene_Office::render(sf::RenderTarget& target) {
    sRender(target);
}