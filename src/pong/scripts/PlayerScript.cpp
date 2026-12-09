#include "GameScript.h"
#include "PlayerScript.h"
#include "engine/GameEngine.h"

PlayerScript::PlayerScript(GameEngine* g, Entity* paddle) : CScript(g), m_paddle(paddle) {

}

void PlayerScript::update(float dt) {
	if (m_paddle->parent()->getComponent<GameScript>().status() == GameStatus::Playing) {
		float speed = 100.0f;

		m_paddle->getComponent<CTransform>().prevPos = m_paddle->getComponent<CTransform>().pos;

		if (m_game->currentScene()->has("Up")) {
			m_paddle->getComponent<CTransform>().pos.y = std::max<float>(
				m_paddle->getComponent<CTransform>().pos.y - (speed * dt),
				0.0f
			);
		}
		else if (m_game->currentScene()->has("Down")) {
			m_paddle->getComponent<CTransform>().pos.y = std::min<float>(
				m_paddle->getComponent<CTransform>().pos.y + (speed * dt),
				m_game->size().y - m_paddle->getComponent<CRectangle>().getLocalBounds().size.y
			);
		}
	}
}