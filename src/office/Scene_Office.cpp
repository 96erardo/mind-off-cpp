#include <fstream>
#include "engine/GameEngine.h"
#include "Scene_Office.h"
#include "scripts/OfficeScript.h"

Scene_Office::Scene_Office(
    GameEngine* game, 
    const std::string& sprites,
    const std::string& script
): m_sceneBuilder(sprites, game, &m_entities, game->assets()) {
    m_game = game;

    init(sprites, script);
};

void Scene_Office::doAction(const Action& action) {
    set(action.name(), action.type() == "START");
};

void Scene_Office::init (const std::string& config, const std::string& script) {
    //std::string command;
    //std::string anim;
    //std::string name;
    //float gridX, gridY, angle = 0;

    //std::ifstream file(config, std::ios::in);

    //if (!file) {
    //    std::cout << "Could not find file: " << config;

    //    return;
    //}

    //while (file >> command) {
    //    if (command == "Tile") {
    //        file >> anim >> gridX >> gridY >> angle;

    //        auto entity = m_entities.addEntity(command);
    //        
    //        entity->addComponent<CAnimation>(
    //            *m_game->assets().getAnimation(anim)
    //        );
    //        
    //        sf::Vector2f pos = gridToMidPixel(entity, gridX, gridY);
    //        entity->addComponent<CTransform>();
    //        entity->getComponent<CTransform>().pos = pos;
    //        entity->getComponent<CTransform>().angle = angle;
    //    } 
    //    else if (command == "Object") {
    //        std::cout << command << std::endl;
    //        file >> anim >> gridX >> gridY >> angle;

    //        auto entity = m_entities.addEntity(command);

    //        entity->addComponent<CAnimation>(
    //            *m_game->assets().getAnimation(anim)
    //        );

    //        sf::Vector2f pos = gridToMidPixel(entity, gridX, gridY);
    //        entity->addComponent<CTransform>();
    //        entity->getComponent<CTransform>().pos = pos;
    //        entity->getComponent<CTransform>().angle = angle;
    //    }
    //    else if (command == "Character") {
    //        file >> name >> anim >> gridX >> gridY;

    //        auto entity = m_entities.addEntity(name);
    //        
    //        entity->addComponent<CAnimation>(
    //            *m_game->assets().getAnimation(anim)
    //        );
    //        
    //        sf::Vector2f pos = gridToMidPixel(entity, gridX, gridY);
    //        entity->addComponent<CTransform>();
    //        entity->getComponent<CTransform>().pos = pos;
    //    }
    //}

    //auto entity = m_entities.addEntity("Script");
    //entity->addComponent<OfficeScript>(m_game, this, script);

    update(0.0f);
}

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
        if (entity->hasComponent<OfficeScript>()) {
            entity->getComponent<OfficeScript>().update(dt);
        }
    }
}


void Scene_Office::sMovement() {
    for (auto& entity : m_entities.getEntities()) {
        if (entity->hasComponent<CAnimation>()) {
            entity->getComponent<CAnimation>().animation.getSprite().setPosition(
                entity->getComponent<CTransform>().pos
            );

            entity->getComponent<CAnimation>().animation.getSprite().setRotation(
                sf::degrees(entity->getComponent<CTransform>().angle)
            );
        }
    }
}

void Scene_Office::sRender(sf::RenderTarget& target) {
    target.clear(sf::Color::White);

    for (auto& entity : m_entities.getEntities()) {
        if (entity->hasComponent<CAnimation>()) {
            target.draw(entity->getComponent<CAnimation>().animation.getSprite());
        }

        if (entity->hasComponent<CTileMap>()) {
            target.draw(entity->getComponent<CTileMap>());
        }
    }
}

void Scene_Office::update(float dt) {
    m_entities.update();
    
    sUpdate(dt);
    sMovement();
}

void Scene_Office::render(sf::RenderTarget& target) {
    sRender(target);
}