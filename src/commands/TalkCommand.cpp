#include "TalkCommand.h"
#include "office/scripts/DialogScript.h"

TalkCommand::TalkCommand(Scene* scene, Entity* dialog, const std::string& name, const std::string& text) : ICommand(scene), m_dialog(dialog), m_name(name), m_text(text) {

}

void TalkCommand::start() {
	m_dialog->setVisible(true);

	m_dialog->getComponent<DialogScript>().talk(m_name, m_text);
}

CommandStatus TalkCommand::update(float dt) {
	if (m_scene->has("Enter")) {
		m_dialog->setVisible(false);

		return CommandStatus::Finished;
	}

	return CommandStatus::Running;
}