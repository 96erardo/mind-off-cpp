#include "MoveCommand.h"

MoveCommand::MoveCommand(Scene* scene, Entity* e, Direction d, int u) : ICommand(scene), m_entity(e), m_units(u), m_dir(d) {
	m_move = getMoveVector(d);
}

void MoveCommand::start() {
	if (m_entity->hasComponent<CTransform>()) {
		m_dest = m_entity->getComponent<CTransform>().pos + (m_move * static_cast<float>(m_units) * 16.0f);
	}
}

CommandStatus MoveCommand::update(float dt) {
	float speed = 40.0f;
	int unit = 16;

	if (!m_entity->hasComponent<CTransform>()) {
		return CommandStatus::Finished;
	}

	auto& transform = m_entity->getComponent<CTransform>();
	auto& sprite = m_entity->getComponent<CAnimSprite>();

	if (m_dir == Direction::UP) {
		sprite.start("up");

		transform.pos.y = std::max(
			transform.pos.y - (speed * dt),
			m_dest.y
		);
	}
	else if (m_dir == Direction::RIGHT) {
		sprite.start("right");

		transform.pos.x = std::min(
			transform.pos.x + (speed * dt),
			m_dest.x
		);
	}
	else if (m_dir == Direction::DOWN) {
		sprite.start("down");

		transform.pos.y = std::min(
			transform.pos.y + (speed * dt),
			m_dest.y
		);
	}
	else {
		sprite.start("left");

		transform.pos.x = std::max(
			transform.pos.x - (speed * dt),
			m_dest.x
		);
	}

	if (transform.pos != m_dest) {
		return CommandStatus::Running;
	}

	sprite.stop();

	return CommandStatus::Finished;
}

sf::Vector2f MoveCommand::getMoveVector(Direction direction) {
	if (direction == Direction::UP) {
		return sf::Vector2f(0, -1);
	}
	else if (direction == Direction::RIGHT) {
		return sf::Vector2f(1, 0);
	}
	else if (direction == Direction::DOWN) {
		return sf::Vector2f(0, 1);
	}
	else {
		return sf::Vector2f(-1, 0);
	}
}