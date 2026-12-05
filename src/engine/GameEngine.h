#pragma once
#include <SFML/Graphics.hpp>
#include <SFML/System.hpp>
#include <map>
#include "Scene.h"
#include "Assets.h"
#include "graphics/Transition.h"

class GameEngine {
    sf::RenderWindow               m_window;
    std::map<std::string, Scene*>  m_scenes;
    std::string                    m_currentScene;
    Assets                         m_assets;
    Transition*                    m_transition = nullptr;
    Scene*                         m_pendingScene = nullptr;
    std::string                    m_pendingSceneName;
    bool                           m_running = true;
    sf::Vector2i                   m_size;

    void init(const sf::Vector2i& size, const std::string& configPath);
    void update(float dt);
    void render();
    void loadAssets(const std::string& path);
    void sUserInput();

public:
    GameEngine(const sf::Vector2i& size, const std::string& configPath);
    ~GameEngine();

    void run();
    void quit();
    bool isRunning();
    const sf::Vector2i& size() const;

    sf::RenderWindow& window();
    Scene* currentScene();
    Assets& assets();

    void changeScene(const std::string& sceneName, Scene* scene, Transition* transition = nullptr);
};
