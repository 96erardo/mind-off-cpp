#include "CPUScript.h"
#include "GameScript.h"

CPUScript::CPUScript(GameEngine* g, Entity* paddle, Entity* ball) : CScript(g), m_paddle(paddle), m_ball(ball), m_speed(100), m_height(50) {

}

void CPUScript::update(float dt) {
	if (m_paddle->parent()->getComponent<GameScript>().status() == GameStatus::Playing) {
		float dist = (
			(m_paddle->getComponent<CTransform>().pos.y + (m_height / 2)) -
			(m_ball->getComponent<CTransform>().pos.y + 5)
		);

		m_paddle->getComponent<CTransform>().prevPos = m_paddle->getComponent<CTransform>().pos;

		if (std::abs(dist) >= (m_speed * dt)) {
			m_paddle->getComponent<CTransform>().pos.y -= m_speed * dt * (dist / std::abs(dist));
		}
		else {
			m_paddle->getComponent<CTransform>().pos.y -= dist;
		}

		m_paddle->getComponent<CTransform>().pos.y = std::clamp<float>(
			m_paddle->getComponent<CTransform>().pos.y,
			0.0f,
			m_game->size().y - (m_height / 2)
		);
	}
}