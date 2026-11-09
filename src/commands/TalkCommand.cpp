#include "TalkCommand.h"
#include "office/scripts/DialogScript.h"

TalkCommand::TalkCommand(Scene* scene, Entity* dialog, const std::string& name, const std::string& text) : ICommand(scene), m_dialog(dialog), m_name(name), m_text(text) {

}

void TalkCommand::start() {
	m_dialog->setVisible(true);

	m_dialog->getComponent<DialogScript>().talk(m_name, m_text);
}

CommandStatus TalkCommand::update(float dt) {
	m_duration = std::min(m_duration + dt, 1.0f);

	if (m_duration >= 1.0f) {
		if (m_scene->has("Enter")) {
			std::cout << "Enter Pressed!" << std::endl;
			m_dialog->setVisible(false);

			return CommandStatus::Finished;
		}
	}

	return CommandStatus::Running;
}