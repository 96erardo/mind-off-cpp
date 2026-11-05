#include <iostream>
#include <map>
#include "EntityManager.h"
#include "Entity.h"

EntityManager::EntityManager() {}

void EntityManager::init() {

}

void EntityManager::update() {
    m_entities.erase(
        std::remove_if(m_entities.begin(), m_entities.end(), [](const std::unique_ptr<Entity>& e) {
            return e->isActive() == false;
            }),
        m_entities.end()
    );

    for (auto& add : m_toAdd) {
        m_entities.push_back(std::move(add));
    }

    m_toAdd.clear();
}

Entity* EntityManager::find(const std::string& name) {
    for (auto& e : m_entities) {
        if (e->name() == name) {
            return e.get();
        }
    }

    for (auto& e : m_toAdd) {
        if (e->name() == name) {
            return e.get();
        }
    }

    throw "Entity not found";
}

Entity* EntityManager::addEntity(const std::string& tag, bool immediate) {
    std::unique_ptr<Entity> entity = std::make_unique<Entity>(m_lastId++, tag);
    Entity* e = entity.get();

    if (immediate) {
        m_entities.push_back(std::move(entity));
    }
    else {
        m_toAdd.push_back(std::move(entity));
    }

    return e;
}

Entity* EntityManager::addEntity(const std::string& tag, const std::string& name, bool immediate) {
    std::unique_ptr<Entity> entity = std::make_unique<Entity>(m_lastId++, tag, name);
    Entity* e = entity.get();

    if (immediate) {
        m_entities.push_back(std::move(entity));
    }
    else {
        m_toAdd.push_back(std::move(entity));
    }

    return e;
}

EntityVec& EntityManager::getEntities() {
    return m_entities;
}