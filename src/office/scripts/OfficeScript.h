#pragma once
#include "engine/components/Components.h"
#include "engine/GameEngine.h"
#include "commands/CommandRunner.h"

class OfficeScript : public CScript {
	CommandRunner m_commandRunner;
public:
	OfficeScript(
		GameEngine* g,
		Entity* e,
		const std::string& commands
	);

	OfficeScript(
		GameEngine* g,
		Entity* e,
		Scene* s,
		const std::string& commands
	);

	void update(float dt) override;
};