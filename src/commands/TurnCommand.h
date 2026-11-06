#pragma once
#include "engine/Entity.h"
#include "Direction.h"
#include "ICommand.h"

class TurnCommand : public ICommand {
	Entity*      m_entity;
	Direction    m_dir;

public:
	TurnCommand(Entity* e, Direction d);

	void start() override;

	CommandStatus update(float dt) override;
};