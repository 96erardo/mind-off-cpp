#include <fstream>
#include <iostream>
#include "CommandRunner.h"
#include "WaitCommand.h"
#include "MoveCommand.h"

CommandRunner::CommandRunner () {}

CommandRunner::CommandRunner(Scene* s, const std::string& config): m_scene(s) {
	init(config);
}

void CommandRunner::init(const std::string& config) {
	std::string command, name;
	float time;
	int dir, amount;

	std::ifstream file(config, std::ios::in);


	while (file >> command) {
		if (command == "WAIT") {
			file >> time;

			m_commands.push_back(
				std::make_unique<WaitCommand>(time)
			);
		}
		else if (command == "MOVE") {
			file >> name >> dir >> amount;

			m_commands.push_back(
				std::make_unique<MoveCommand>(
					m_scene->getEntity(name),
					Direction{ dir },
					amount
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

		std::cout << "Finished" << std::endl;

		++m_current;
		m_started = false;
	}
}