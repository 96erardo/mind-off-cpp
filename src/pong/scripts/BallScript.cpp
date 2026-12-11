#include "BallScript.h"

BallScript::BallScript(GameEngine* game, Entity* entity): CScript(game, entity), m_status(BallStatus::Stopped) {

}

void BallScript::start() {
	m_status = BallStatus::Preparing;
	m_elapsed = 0.0f;
	getComponent<CTransform>().vel = { 0.0f,0.0f };
}

void BallScript::update(float dt) {
	if (m_status == BallStatus::Preparing) {
		m_elapsed = std::min<float>(m_elapsed + dt, 1.0f);

		if (m_elapsed == 1.0f) {
			m_status = BallStatus::Playing;
			getComponent<CTransform>().vel = m_vel;
		}
	}	
	else if (m_status == BallStatus::Playing) {

	}
}