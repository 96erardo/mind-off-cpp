#pragma once
#include <iostream>
#include <memory>
#include <map>
#include "Entity.h"

typedef std::vector<std::unique_ptr<Entity>> EntityVec;

class EntityManager {
    size_t                           m_lastId = 0;
    EntityVec                        m_entities;
    EntityVec                        m_toAdd;

public:
    EntityManager();

    void init();

    void update();

    Entity* find (const std::string& name);

    Entity* addEntity(const std::string& tag, bool immediate = false);

    Entity* addEntity(const std::string& tag, const std::string& name, bool immediate = false);

    EntityVec& getEntities();
};
