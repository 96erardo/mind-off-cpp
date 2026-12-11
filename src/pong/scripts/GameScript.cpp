#include "GameScript.h"

GameScript::GameScript (GameEngine* game, Entity* entity): 
	CScript(game, entity),  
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