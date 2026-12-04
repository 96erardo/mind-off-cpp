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