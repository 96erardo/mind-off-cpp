#pragma once
#include "engine/components/Components.h"
#include "engine/GameEngine.h"
#include "commands/CommandRunner.h"

class PongScript : public CScript {
	CommandRunner m_commandRunner;
public:
	PongScript(
		GameEngine* g,
		Entity* e,
		const std::string& commands
	);

	PongScript(
		GameEngine* g,
		Entity* e,
		Scene* s,
		const std::string& commands
	);

	void update(float dt) override;
};