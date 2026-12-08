#include "GameScript.h"

GameScript::GameScript (GameEngine* g, Entity* controller): 
	CScript(g), 
	m_controller(controller), 
	m_status(GameStatus::Preparing) {}

GameStatus GameScript::status() const {
	return m_status;
}

void GameScript::start () {
	std::cout << "Game Started" << std::endl;

	m_status = GameStatus::Playing;
}

void GameScript::update(float dt) {

}