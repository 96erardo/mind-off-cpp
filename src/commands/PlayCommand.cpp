#include "PlayCommand.h"
#include "pong/scripts/GameScript.h"

PlayCommand::PlayCommand(Scene* scene, Entity* controller) : ICommand(scene), m_controller(controller) {

}

void PlayCommand::start() {
	m_controller->getComponent<GameScript>().start();
}

CommandStatus PlayCommand::update(float dt) {
	GameStatus status = m_controller->getComponent<GameScript>().status();

	if (status == GameStatus::Won || status == GameStatus::Lost) {
		return CommandStatus::Finished;
	}

	return CommandStatus::Running;
}

