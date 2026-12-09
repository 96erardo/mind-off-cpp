#pragma once
#include "Entity.h"
#include <SFML/System.hpp>

class Physics {
public:
    sf::Vector2f GetOverlap(Entity*, Entity*) const;
    sf::Vector2f GetPreviousOverlap(Entity*, Entity*) const;
};