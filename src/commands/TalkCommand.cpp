#include "TalkCommand.h"
#include "office/scripts/DialogScript.h"

TalkCommand::TalkCommand(Entity* dialog, const std::string& name, const std::string& text) : m_dialog(dialog), m_name(name), m_text(text) {

}

void TalkCommand::start() {

}

CommandStatus TalkCommand::update(float dt) {
	auto& dialog = m_dialog->getComponent<DialogScript>();

	dialog.talk(m_name, m_text);

	return CommandStatus::Finished;
}