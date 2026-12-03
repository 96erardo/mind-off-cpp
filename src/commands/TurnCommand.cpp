#include "TurnCommand.h"

TurnCommand::TurnCommand(Scene* scene, Entity* entity, Direction dir): ICommand(scene),  m_entity(entity), m_dir(dir) {}

void TurnCommand::start() {}

CommandStatus TurnCommand::update(float dt) {
	if (m_dir == Direction::UP) {
		m_entity->getComponent<CAnimSprite>().set("up");
	}
	else if (m_dir == Direction::RIGHT) {
		m_entity->getComponent<CAnimSprite>().set("right");
	}
	else if (m_dir == Direction::DOWN) {
		m_entity->getComponent<CAnimSprite>().set("down");
	}
	else if (m_dir == Direction::LEFT) {
		m_entity->getComponent<CAnimSprite>().set("left");
	}

	return CommandStatus::Finished;
}