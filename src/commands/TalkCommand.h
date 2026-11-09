#pragma once
#include "ICommand.h"
#include "engine/Entity.h"
#include "engine/components/Components.h"

class TalkCommand : public ICommand {
	std::string m_name;
	std::string m_text;
	Entity*     m_dialog;
	float       m_duration = 0.0f;

public:
	TalkCommand(Scene* scene, Entity* dialog, const std::string& name, const std::string& m_text);

	void start() override;

	CommandStatus update(float dt) override;
};