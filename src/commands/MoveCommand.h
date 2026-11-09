#pragma once
#include <SFML/System.hpp>
#include "engine/Entity.h"
#include "Direction.h"
#include "ICommand.h"

class MoveCommand : public ICommand {
	int          m_units;
	Entity*      m_entity;
	Direction    m_dir;
	sf::Vector2f m_move;
	sf::Vector2f m_dest;

	sf::Vector2f getMoveVector (Direction d);

public:
	MoveCommand(Scene* scene, Entity* e, Direction d, int u);

	void start() override;
	CommandStatus update(float dt) override;
};