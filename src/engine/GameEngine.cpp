#include <map>
#include <fstream>
#include <SFML/Graphics.hpp>
#include "GameEngine.h"
#include "Action.h"

GameEngine::GameEngine(const sf::Vector2i& size, const std::string& configPath): m_size(size) {
    init(size, configPath);
};

GameEngine::~GameEngine() {
    auto* scene = currentScene();

    if (scene != nullptr) {
        delete scene;
    }
}

void GameEngine::init(const sf::Vector2i& size, const std::string& configPath) {
    m_assets = Assets();

    m_window = sf::RenderWindow(
        sf::VideoMode(sf::Vector2u(size.x, size.y)),
        "Mind Off",
        sf::Style::Default,
        sf::State::Windowed
    );

    m_window.setFramerateLimit(60);

    loadAssets(configPath);
}

const sf::Vector2i& GameEngine::size() const {
    return m_size;
}

void GameEngine::changeScene(const std::string& sceneName, Scene* scene, Transition* transition) {
    auto currentScene = m_scenes.find(m_currentScene);

    if (transition) {
        m_transition = transition;
        m_pendingScene = scene;
        m_pendingSceneName = sceneName;

        m_transition->init(
            m_window,
            currentScene != m_scenes.end() ? currentScene->second : nullptr,
            m_pendingScene
        );

        m_transition->start();

        return;
    }

    if (currentScene != m_scenes.end()) {
        delete currentScene->second;
        m_scenes.erase(currentScene);
    }

    m_currentScene = sceneName;
    m_scenes.insert_or_assign(sceneName, scene);
}

void GameEngine::update(float dt) {    
    sUserInput();
    
    if (m_transition && m_transition->started()) {
        m_transition->update(dt);

        if (m_transition->finished()) {
            delete m_transition;
            m_transition = nullptr;

            auto currentScene = m_scenes.find(m_currentScene);

            if (currentScene != m_scenes.end()) {
                delete currentScene->second;
                m_scenes.erase(currentScene);
            }

            m_currentScene = m_pendingSceneName;
            m_scenes.insert_or_assign(m_currentScene, m_pendingScene);
            m_pendingScene = nullptr;
            m_pendingSceneName.clear();
        }
    }
    else {
        currentScene()->update(dt);
    }
}

void GameEngine::render() {
    m_window.clear(sf::Color::White);

    if (m_transition && m_transition->started()) {
        m_transition->render(m_window);
    }
    else {
        currentScene()->render(m_window);
    }

    m_window.display();
}

void GameEngine::run() {
    sf::Clock clock;

    while (m_window.isOpen() && isRunning()) {
        float dt = clock.restart().asSeconds();

        update(dt);
        render();
    }
}

void GameEngine::quit() {
    m_running = false;
}

Scene* GameEngine::currentScene() {
    return m_scenes[m_currentScene];
}

bool GameEngine::isRunning() {
    return m_running == true;
}

sf::RenderWindow& GameEngine::window() {
    return m_window;
}

Assets& GameEngine::assets() {
    return m_assets;
}

void GameEngine::loadAssets(const std::string& path) {
    std::string command;
    std::string name;
    std::string filePath;
    std::string texture;
    int frames = 0;
    int duration = 0;

    std::ifstream file(path, std::ios::in);

    if (!file) {
        std::cout << "Could not find file: " << path;

        return;
    }

    while (file >> command) {
        if (command == "Font") {
            file >> name >> filePath;

            m_assets.addFont(
                name,
                filePath
            );

        }
        else if (command == "Texture") {
            file >> name >> filePath;

            m_assets.addTexture(
                name,
                filePath
            );

        }
        else if (command == "Animation") {
            file >> name >> texture >> frames >> duration;

            m_assets.addAnimation(
                name,
                *(m_assets.getTexture(texture)),
                frames,
                duration
            );
        }
    }
}

void GameEngine::sUserInput() {
    while (const std::optional event = m_window.pollEvent()) {
        if (event->is<sf::Event::Closed>()) {
            m_window.close();
        }

        if (const auto* keyPressed = event->getIf<sf::Event::KeyPressed>()) {
            if (currentScene()->getBindings().find(keyPressed->code) == currentScene()->getBindings().end()) {
                continue;
            }

            currentScene()->doAction(Action(currentScene()->getBindings().at(keyPressed->code), "START"));

        }

        if (const auto* keyReleased = event->getIf<sf::Event::KeyReleased>()) {
            if (currentScene()->getBindings().find(keyReleased->code) == currentScene()->getBindings().end()) {
                continue;
            }

            currentScene()->doAction(Action(currentScene()->getBindings().at(keyReleased->code), "END"));
        }
    }
}
