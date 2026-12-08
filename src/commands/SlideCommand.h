#pragma once
#include "ICommand.h"
#include "engine/Entity.h"

class SlideCommand : public ICommand {
private:
	Entity*     m_slide;
	std::string m_texture;
	std::string m_action;
	float       m_slideTime;
	float       m_waitTime;
	float       m_elapsed;

public:
	SlideCommand(Scene* scene, Entity* slide, const std::string& textureName, float slideTime, float waitTime); // Action = OPEN

	SlideCommand(Scene* scene, Entity* slide, float slideTime, float waitTime); // Action = CLOSE

	void start() override;

	CommandStatus update(float dt) override;
};