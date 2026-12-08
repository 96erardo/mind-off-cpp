#pragma once
#include "ICommand.h"

class PlayCommand : public ICommand {
	Entity* m_controller;

public:
	PlayCommand(Scene* scene, Entity* controller);

	void start() override;

	CommandStatus update(float dt) override;
};