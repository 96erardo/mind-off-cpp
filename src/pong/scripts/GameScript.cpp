#include "GameScript.h"
#include "BallScript.h"


GameScript::GameScript (GameEngine* game, Entity* entity): 
	CScript(game, entity),  
	m_status(GameStatus::Preparing) {}

GameStatus GameScript::status() const {
	return m_status;
}

void GameScript::start () {
	m_status = GameStatus::Playing;

	children("Ball")->getComponent<BallScript>().start();
}

void GameScript::update(float dt) {

}