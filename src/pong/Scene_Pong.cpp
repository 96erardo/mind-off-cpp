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

        for (size_t j = i + 1; j < entities.size(); ++j) {
            auto& collider = entities[j];
            
            if (!collider->hasComponent<CBoundingBox>() || !collider->hasComponent<CTransform>()) {
                continue;
            }

            auto overlap = m_physics.GetOverlap(entity.get(), collider.get());
            
            if (overlap.x <= 0 || overlap.y <= 0) {
                continue;
            }

            auto prevOverlap = m_physics.GetPreviousOverlap(entity.get(), collider.get());
            auto& a = entity->getComponent<CTransform>();
            auto& b = collider->getComponent<CTransform>();

            // The axis that was separated last frame identifies the collision side.
            // For corner hits or existing overlaps, use the smaller correction.
            bool resolveX = prevOverlap.x <= 0 && prevOverlap.y > 0;
            
            if ((prevOverlap.x <= 0) == (prevOverlap.y <= 0)) {
                resolveX = overlap.x < overlap.y;
            }

            float& aPos = resolveX ? a.pos.x : a.pos.y;
            float& bPos = resolveX ? b.pos.x : b.pos.y;
            float aPrev = resolveX ? a.prevPos.x : a.prevPos.y;
            float bPrev = resolveX ? b.prevPos.x : b.prevPos.y;
            float penetration = resolveX ? overlap.x : overlap.y;
            float direction = aPrev == bPrev ? (aPos < bPos ? -1.0f : 1.0f)
                                             : (aPrev < bPrev ? -1.0f : 1.0f);

            // Share the correction according to how much each object moved.
            float aMovement = std::abs(aPos - aPrev);
            float bMovement = std::abs(bPos - bPrev);
            float totalMovement = aMovement + bMovement;
            float aShare = totalMovement > 0 ? aMovement / totalMovement : 0.5f;
            aPos += direction * penetration * aShare;
            bPos -= direction * penetration * (1.0f - aShare);

            if (entity->hasComponent<CDrawable>()) {
                entity->getComponent<CDrawable>().setPosition(a.pos);
            }
            if (collider->hasComponent<CDrawable>()) {
                collider->getComponent<CDrawable>().setPosition(b.pos);
            }
            if (entity->hasComponent<CScript>()) {
                entity->getComponent<CScript>().onCollide(collider.get());
            }
            if (collider->hasComponent<CScript>()) {
                collider->getComponent<CScript>().onCollide(entity.get());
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
