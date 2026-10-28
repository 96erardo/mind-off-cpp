#pragma once
#include "engine/components/Components.h"
#include "engine/GameEngine.h"
#include "commands/CommandRunner.h"

class OfficeScript : public CScript {
	CommandRunner m_commandRunner;
public:
	OfficeScript(
		GameEngine* g,
		const std::string& commands
	);

	OfficeScript(
		GameEngine* g,
		Scene* s,
		const std::string& commands
	);

	void update(float dt) override;
};