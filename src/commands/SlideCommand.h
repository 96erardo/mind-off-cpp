#pragma once
#include "ICommand.h"
#include "engine/Entity.h"

class SlideCommand : public ICommand {
private:
	Entity*     m_slide;
	std::string m_texture;
public:
	SlideCommand(Scene* scene, Entity* slide, const std::string& textureName);

	void start() override;

	CommandStatus update(float dt) override;
};