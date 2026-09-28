#pragma once
#include <iostream>
#include <map>
#include "Action.h"
#include "EntityManager.h"

class GameEngine;

typedef std::map<sf::Keyboard::Key, std::string> Bindings;
typedef std::map<std::string, bool> ActionMap;

class Scene {
protected:
    GameEngine*   m_game;
    EntityManager m_entities;
    Bindings      m_bindings;
    ActionMap     m_actionMap;
    int           m_currentFrame;
    bool          m_paused;
    bool          m_hasEnded;

    virtual void init(const std::string& path) = 0;
    virtual void sRender(sf::RenderTarget& target) = 0;

public:
    virtual ~Scene() = default;

    virtual void update(float dt) = 0;
    virtual void render(sf::RenderTarget& target) = 0;
    virtual void doAction(const Action& action) = 0;

    const Bindings& getBindings() const;

    void set(const std::string& action, bool value);
    bool has(const std::string& action);
    bool pressed(const std::string& action);
    
    void registerBinding(sf::Keyboard::Key code, const std::string& name);
};