#pragma once
#include "ICommand.h"

class WaitCommand : public ICommand {
	float m_duration;
	float m_elapsed = 0.0;

public:
	WaitCommand(Scene* scene, float d);

	void start () override;
	CommandStatus update(float dt) override;
};