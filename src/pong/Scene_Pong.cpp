#include <fstream>
#include "engine/GameEngine.h"
#include "Scene_Pong.h"

Scene_Pong::Scene_Pong(
    GameEngine* game,
    const std::string& specFile
) : m_sceneBuilder(specFile, game, this) {
    m_game = game;

    init();
};

void Scene_Pong::init() {
    registerBinding(sf::Keyboard::Key::Enter, "Enter");
    registerBinding(sf::Keyboard::Key::Space, "Enter");
    registerBinding(sf::Keyboard::Key::W,     "Up");
    registerBinding(sf::Keyboard::Key::Up,    "Up");
    registerBinding(sf::Keyboard::Key::S,     "Down");
    registerBinding(sf::Keyboard::Key::Down,  "Down");
}

void Scene_Pong::doAction(const Action& action) {
    set(action.name(), action.type() == "START");
};

void Scene_Pong::sUpdate(float dt) {
    for (auto& entity : m_entities.getEntities()) {
        if (entity->hasComponent<CScript>()) {
            entity->getComponent<CScript>().update(dt);
        }
    }
}


void Scene_Pong::sMovement(float dt) {
    for (auto& entity : m_entities.getEntities()) {
        if (entity->hasComponent<CTransform>()) {
            entity->getComponent<CTransform>().prevPos = entity->getComponent<CTransform>().pos;
            entity->getComponent<CTransform>().pos += (entity->getComponent<CTransform>().vel * dt);

            if (entity->hasComponent<CDrawable>()) {
                entity->getComponent<CDrawable>().setPosition(
                    entity->getComponent<CTransform>().pos
                );
            }
        }
    }
}

void Scene_Pong::sCollision() {
    for (auto& entity : m_entities.getEntities()) {
        if (entity->hasComponent<CBoundingBox>()) {
            for (auto& collider : m_entities.getEntities()) {
                if (collider->name() != entity->name() && collider->hasComponent<CBoundingBox>()) {
                    if (entity->hasComponent<CScript>()) {
                        entity->getComponent<CScript>().onCollide(collider.get());
                    }
                }
            }
        }
    }
}

void Scene_Pong::sAnimation() {
    for (auto& entity : m_entities.getEntities()) {
        if (entity->hasComponent<CAnimSprite>()) {
            entity->getComponent<CAnimSprite>().update();
        }
    }
}

void Scene_Pong::sRender(sf::RenderTarget& target) {
    target.clear(sf::Color::White);

    for (auto& entity : m_entities.getEntities()) {
        if (entity->hasComponent<CDrawable>() && entity->isVisible()) {
            target.draw(entity->getComponent<CDrawable>());
        }
    }
}

void Scene_Pong::update(float dt) {
    m_entities.update();

    sMovement(dt);
    sUpdate(dt);
    sCollision();
    sAnimation();
}

void Scene_Pong::render(sf::RenderTarget& target) {
    sRender(target);
}