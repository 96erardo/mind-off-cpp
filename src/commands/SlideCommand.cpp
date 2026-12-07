#include "SlideCommand.h"
#include "pong/scripts/SlideScript.h"

SlideCommand::SlideCommand (Scene* scene, Entity* slide, const std::string& textureName, float slideTime, float waitTime, const std::string& action): 
	ICommand(scene),
	m_slide(slide),
	m_texture(textureName),
	m_slideTime(slideTime), 
	m_waitTime(waitTime),
	m_elapsed(0.0f),
	m_action(action) {}

void SlideCommand::start() {
	if (m_action == "OPEN") {
		m_slide->getComponent<SlideScript>().open(m_texture, m_slideTime);
	}
	else {
		m_slide->getComponent<SlideScript>().close(m_slideTime);
	}
}

CommandStatus SlideCommand::update(float dt) {
	SlideStatus status = m_slide->getComponent<SlideScript>().status();

	if (m_action == "OPEN" && status == SlideStatus::Open) {
		m_elapsed = std::min<float>(m_elapsed + dt, m_waitTime);

		if (m_elapsed == m_waitTime) {
			return CommandStatus::Finished;
		}
	}

	if (m_action == "CLOSE" && status == SlideStatus::Closed) {
		m_elapsed = std::min<float>(m_elapsed + dt, m_waitTime);

		if (m_elapsed == m_waitTime) {
			return CommandStatus::Finished;
		}
	}

	return CommandStatus::Running;
}