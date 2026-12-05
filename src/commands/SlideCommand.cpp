#include "SlideCommand.h"
#include "pong/scripts/SlideScript.h"

SlideCommand::SlideCommand (Scene* scene, Entity* slide, const std::string& textureName): 
	ICommand(scene),
	m_slide(slide),
	m_texture(textureName) {}

void SlideCommand::start() {
	std::cout << "Start sliding" << std::endl;

	m_slide->getComponent<SlideScript>().open();
}

CommandStatus SlideCommand::update(float dt) {
	
	return CommandStatus::Running;
}