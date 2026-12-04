#pragma once
#include "engine/components/Components.h"
#include "engine/GameEngine.h"
#include "commands/CommandRunner.h"

class PongScript : public CScript {
	CommandRunner m_commandRunner;
public:
	PongScript(
		GameEngine* g,
		const std::string& commands
	);

	PongScript(
		GameEngine* g,
		Scene* s,
		const std::string& commands
	);

	void update(float dt) override;
};