#include "GameScript.h"
#include "PlayerScript.h"
#include "engine/GameEngine.h"

PlayerScript::PlayerScript(GameEngine* game, Entity* entity) : CScript(game, entity) {

}

void PlayerScript::update(float dt) {
	if (parent()->getComponent<GameScript>().status() == GameStatus::Playing) {
		float speed = 100.0f;

		getComponent<CTransform>().prevPos = getComponent<CTransform>().pos;

		if (m_game->currentScene()->has("Up")) {
			getComponent<CTransform>().pos.y = std::max<float>(
				getComponent<CTransform>().pos.y - (speed * dt),
				0.0f
			);
		}
		else if (m_game->currentScene()->has("Down")) {
			getComponent<CTransform>().pos.y = std::min<float>(
				getComponent<CTransform>().pos.y + (speed * dt),
				m_game->size().y - getComponent<CRectangle>().getLocalBounds().size.y
			);
		}
	}
}