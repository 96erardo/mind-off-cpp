#include "Scene_Office.h"
#include "GameEngine.h"
#include <fstream>

Scene_Office::Scene_Office(GameEngine* game, const std::string& config) {
    m_game = game;

    init(config);
};

void Scene_Office::doAction(const Action& action) {
    set(action.name(), action.type() == "START");
};

void Scene_Office::init (const std::string& config) {
    std::string command;
    std::string anim;
    int gridX, gridY = 0;

    std::ifstream file(config, std::ios::in);

    if (!file) {
        std::cout << "Could not find file: " << config;

        return;
    }

    while (file >> command) {
        if (command == "Sprite") {
            file >> anim >> gridX >> gridY;

            auto entity = m_entities.addEntity(command);

            entity->addComponent<CTransform>();
            
            entity->addComponent<CAnimation>(
                *m_game->assets().getAnimation(anim)
            );

            setGridPositionToPixel(entity, gridX, gridY);
        }
    }

    update();
}

void Scene_Office::setGridPositionToPixel (Entity* entity, int gridX, int gridY) {
	auto animation = entity->getComponent<CAnimation>();
	sf::Vector2i size = animation.animation.getSize();
    sf::Vector2u wSize = m_game->window().getSize();

    std::cout << "window size: " << wSize.x << "x" << wSize.y << std::endl;

	entity->getComponent<CTransform>().pos = sf::Vector2f(
		(gridX * 16.0f) + (size.x / 2),
        wSize.y - ((size.x / 2) - (gridY * 16.0f))
	);

    std::cout << "entity origin: " << entity->getComponent<CAnimation>().animation.getSprite().getOrigin().x;
    std::cout << "x" << entity->getComponent<CAnimation>().animation.getSprite().getOrigin().y << std::endl;
    std::cout << "entity position: " << entity->getComponent<CTransform>().pos.x;
    std::cout << "x" << entity->getComponent<CTransform>().pos.y << std::endl;
}


void Scene_Office::sMovement() {
    for (auto entity : m_entities.getEntities()) {
        if (entity->hasComponent<CAnimation>()) {
            entity->getComponent<CAnimation>().animation.getSprite().setPosition(
                entity->getComponent<CTransform>().pos
            );
        }
    }
}

void Scene_Office::sRender(sf::RenderTarget& target) {
    target.clear(sf::Color::White);

    for (auto entity : m_entities.getEntities()) {
        if (entity->hasComponent<CAnimation>()) {
            target.draw(entity->getComponent<CAnimation>().animation.getSprite());
        }
    }
}

void Scene_Office::update() {
    m_entities.update();

    sMovement();
}

void Scene_Office::render(sf::RenderTarget& target) {
    sRender(target);
}