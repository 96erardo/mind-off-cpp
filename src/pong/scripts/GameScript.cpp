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

	children("Ball")->getComponent<BallScript>().start(m_turn, 1.0f);
}

void GameScript::update(float dt) {

}

void GameScript::computeNext() {
	if (m_serves % m_servesPerPlayer == 0) {
		m_turn = m_turn == Side::Left ? Side::Right : Side::Left;
	}

	m_serves += 1;
}

void GameScript::score(Side side) {
	if (side == Side::Left) {
		m_lScore++;

		children("LeftScore")->getComponent<CText>().setString(std::to_string(m_lScore));
	}
	else {
		m_rScore++;

		children("RightScore")->getComponent<CText>().setString(std::to_string(m_rScore));
	}

	computeNext();

	children("Ball")->getComponent<BallScript>().start(m_turn, 2.0f);

	handlePoint();
}

void GameScript::handlePoint() {
	if (m_lScore == 10 && m_rScore == 10) {
		m_servesPerPlayer = 1;
	}
	else if (m_lScore > 10 && (m_lScore - m_rScore) >= 2) {
		m_status = GameStatus::Won;

		children("Ball")->getComponent<BallScript>().stop();
	}
	else if (m_rScore > 10 && (m_rScore - m_lScore) >= 2) {
		m_status = GameStatus::Lost;

		children("Ball")->getComponent<BallScript>().stop();
	}
}