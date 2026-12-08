#include <fstream>
#include <iostream>
#include "CommandRunner.h"
#include "WaitCommand.h"
#include "MoveCommand.h"
#include "TurnCommand.h"
#include "TalkCommand.h"
#include "SlideCommand.h"
#include "PlayCommand.h"

CommandRunner::CommandRunner () {}

CommandRunner::CommandRunner(Scene* s, const std::string& config): m_scene(s) {
	init(config);
}

void CommandRunner::init(const std::string& config) {
	std::string command, name, text, action;
	float time, duration;
	int dir, amount;

	std::ifstream file(config, std::ios::in);

	m_status = CommandStatus::Running;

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

			std::size_t pos = 0;
			while ((pos = text.find("\\n", pos)) != std::string::npos) {
				text.replace(pos, 2, "\n");
				++pos;
			}

			m_commands.push_back(
				std::make_unique<TalkCommand>(
					m_scene,
					m_scene->getEntity("DialogBox"),
					name,
					text
				)
			);
		}
		else if (command == "SLIDE") {
			file >> action;

			if (action == "OPEN") {
				file >> time >> duration >> name;

				m_commands.push_back(
					std::make_unique<SlideCommand>(
						m_scene,
						m_scene->getEntity("Slides"),
						name,
						duration,
						time
					)
				);

			}
			else {
				file >> time >> duration;

				m_commands.push_back(
					std::make_unique<SlideCommand>(
						m_scene,
						m_scene->getEntity("Slides"),
						duration,
						time
					)
				);
			}

		}
		else if (command == "PLAY") {
			m_commands.push_back(
				std::make_unique<PlayCommand>(
					m_scene,
					m_scene->getEntity("GameController")
				)
			);
		}
	}
}

void CommandRunner::update(float dt) {
	if (m_current < m_commands.size()) {
		const CommandStatus status = m_commands[m_current]->update(dt);

		if (status == CommandStatus::Finished) {
			++m_current;
			
			if (m_current < m_commands.size()) {
				m_commands[m_current]->start();
			}
			else {
				m_status = CommandStatus::Finished;
			}
		}
	}
}

bool CommandRunner::isRunning() const {
	return m_status == CommandStatus::Running;
}

bool CommandRunner::isFinished() const {
	return m_status == CommandStatus::Finished;
}