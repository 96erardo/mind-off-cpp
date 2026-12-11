#include "CPUScript.h"
#include "GameScript.h"
#include "engine/Entity.h"

CPUScript::CPUScript(GameEngine* game, Entity* entity, Entity* ball) : CScript(game, entity), m_ball(ball), m_speed(100), m_height(50) {

}

void CPUScript::update(float dt) {
	if (parent()->getComponent<GameScript>().status() == GameStatus::Playing) {
		float dist = (
			(getComponent<CTransform>().pos.y + (m_height / 2)) -
			(m_ball->getComponent<CTransform>().pos.y + 5)
		);

		getComponent<CTransform>().prevPos = getComponent<CTransform>().pos;

		if (std::abs(dist) >= (m_speed * dt)) {
			getComponent<CTransform>().pos.y -= m_speed * dt * (dist / std::abs(dist));
		}
		else {
			getComponent<CTransform>().pos.y -= dist;
		}

		getComponent<CTransform>().pos.y = std::clamp<float>(
			getComponent<CTransform>().pos.y,
			0.0f,
			m_game->size().y - (m_height / 2)
		);
	}
}