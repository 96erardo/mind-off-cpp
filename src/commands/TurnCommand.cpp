#include "TurnCommand.h"

TurnCommand::TurnCommand(Entity* entity, Direction dir): m_entity(entity), m_dir(dir) {}

void TurnCommand::start() {}

CommandStatus TurnCommand::update(float dt) {
	if (m_dir == Direction::UP) {
		m_entity->getComponent<CAnimSprite>().set("up");
	}
	else if (m_dir == Direction::RIGHT) {
		m_entity->getComponent<CAnimSprite>().set("up");
	}
	else if (m_dir == Direction::DOWN) {
		m_entity->getComponent<CAnimSprite>().set("up");
	}
	else if (m_dir == Direction::LEFT) {
		m_entity->getComponent<CAnimSprite>().set("up");
	}

	return CommandStatus::Finished;
}