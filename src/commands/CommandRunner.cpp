#include <fstream>
#include <iostream>
#include "CommandRunner.h"
#include "WaitCommand.h"
#include "MoveCommand.h"
#include "TurnCommand.h"
#include "TalkCommand.h"

CommandRunner::CommandRunner () {}

CommandRunner::CommandRunner(Scene* s, const std::string& config): m_scene(s) {
	init(config);
}

void CommandRunner::init(const std::string& config) {
	std::string command, name, text;
	float time;
	int dir, amount;

	std::ifstream file(config, std::ios::in);

	while (file >> command) {
		if (command == "WAIT") {
			file >> time;

			m_commands.push_back(
				std::make_unique<WaitCommand>(m_scene, time)
			);
		}
		else if (command == "MOVE") {
			file >> name >> dir >> amount;

			m_commands.push_back(
				std::make_unique<MoveCommand>(
					m_scene,
					m_scene->getEntity(name),
					Direction{ dir },
					amount
				)
			);
		}
		else if (command == "TURN") {
			file >> name >> dir;

			m_commands.push_back(
				std::make_unique<TurnCommand>(
					m_scene,
					m_scene->getEntity(name),
					Direction{ dir }
				)
			);
		}
		else if (command == "TALK") {
			file >> name;
			std::getline(file >> std::ws, text);

			m_commands.push_back(
				std::make_unique<TalkCommand>(
					m_scene,
					m_scene->getEntity("DialogBox"),
					name,
					text
				)
			);
		}
	}
}

void CommandRunner::update(float dt) {
	while (m_current < m_commands.size()) {
		auto& command = m_commands[m_current];

		if (!m_started) {
			command->start();
			m_started = true;
		}

		const CommandStatus status = command->update(dt);

		if (status == CommandStatus::Running || status == CommandStatus::Failed) {
			return;
		}

		++m_current;
		m_started = false;
	}
}