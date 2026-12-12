#include <cmath>
#include <fstream>
#include "engine/GameEngine.h"
#include "engine/Physics.h"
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
    auto& entities = m_entities.getEntities();
    
    for (size_t i = 0; i < entities.size(); ++i) {
        auto& entity = entities[i];

        if (!entity->hasComponent<CBoundingBox>() || !entity->hasComponent<CTransform>()) {
            continue;
        }

        for (size_t j = 0; j < entities.size(); ++j) {
            auto& collider = entities[j];

            if (i == j || !collider->hasComponent<CBoundingBox>() || !collider->hasComponent<CTransform>()) {
                continue;
            }

            auto overlap = m_physics.GetOverlap(entity.get(), collider.get());
            
            if (overlap.x <= 0 || overlap.y <= 0) {
                continue;
            }

            if (!entity->getComponent<CBoundingBox>().fixed && !collider->getComponent<CBoundingBox>().area) {
                auto prevOverlap = m_physics.GetPreviousOverlap(entity.get(), collider.get());


                if (prevOverlap.x > 0) {
                    if (entity->getComponent<CTransform>().prevPos.y > collider->getComponent<CTransform>().prevPos.y) {
                        entity->getComponent<CTransform>().pos += sf::Vector2f(0.0f, overlap.y);
                    }
                    else {
                        entity->getComponent<CTransform>().pos -= sf::Vector2f(0.0f, overlap.y);
                    }
                }
                else if (prevOverlap.y > 0) {
                    if (entity->getComponent<CTransform>().prevPos.x > collider->getComponent<CTransform>().prevPos.x) {
                        entity->getComponent<CTransform>().pos += sf::Vector2f(overlap.x, 0.0f);
                    }
                    else {
                        entity->getComponent<CTransform>().pos -= sf::Vector2f(overlap.x, 0.0f);
                    }
                }
            }

            if (entity->hasComponent<CScript>()) {
                entity->getComponent<CScript>().onCollide(collider.get());
            }
        }
    }
}

void Scene_Pong::sAnimation() {
    for (auto& entity : m_entities.getEntities()) {
        if (entity->hasComponent<CDrawable>()) {
            entity->getComponent<CDrawable>().setPosition(
                entity->getComponent<CTransform>().pos
            );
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
