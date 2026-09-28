#include <algorithm>
#include <iostream>
#include "WaitCommand.h"

WaitCommand::WaitCommand (float d): m_duration (d) {

}

void WaitCommand::start () {
	
}

CommandStatus WaitCommand::update(float dt) {
	m_elapsed = std::clamp(m_elapsed + dt, 0.0f, m_duration);

	if (m_elapsed >= m_duration) {
		std::cout << "Finished" << std::endl;
		return CommandStatus::Finished;
	}
	else {
		return CommandStatus::Running;
	}
}