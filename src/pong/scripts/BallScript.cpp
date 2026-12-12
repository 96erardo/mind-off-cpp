#include "BallScript.h"
#include "engine/Entity.h"
#include "engine/GameEngine.h"

BallScript::BallScript(GameEngine* game, Entity* entity): CScript(game, entity), m_status(BallStatus::Stopped) {
	
}

void BallScript::start(Side turn, float time) {
	m_status = BallStatus::Preparing;
	m_prepareTime = time;
	m_elapsed = 0.0f;

	float scale = static_cast<float>(std::rand()) / static_cast<float>(RAND_MAX);

	m_direction.x = turn == Side::Left ? -1 : 1;
	m_direction.y = -1 + scale * 2;

	getComponent<CTransform>().pos = sf::Vector2f(
		(m_game->size().x / 2) - getComponent<CBoundingBox>().halfSize.x,
		(m_game->size().y / 2) - getComponent<CBoundingBox>().halfSize.y
	);

	getComponent<CTransform>().vel = sf::Vector2f(0.0f, 0.0f);
}

void BallScript::update(float dt) {
	if (m_status == BallStatus::Preparing) {
		m_elapsed = std::min<float>(m_elapsed + dt, m_prepareTime);

		if (m_elapsed == m_prepareTime) {
			m_status = BallStatus::Playing;
			
			getComponent<CTransform>().vel = m_direction.normalized() * m_speed;
		}
	}	
	else if (m_status == BallStatus::Playing) {

	}
}

void BallScript::stop() {
	m_status = BallStatus::Finished;

	getComponent<CTransform>().vel = sf::Vector2f(0.0f, 0.0f);
}

void BallScript::onCollide(Entity* collider) {
	if (collider->tag() == "Paddle") {
		float aCenter = getComponent<CTransform>().pos.y + getComponent<CBoundingBox>().halfSize.y;
		float bCenter = collider->getComponent<CTransform>().pos.y + collider->getComponent<CBoundingBox>().halfSize.y;
		float dist = aCenter - bCenter;

		m_direction.x *= -1;
		m_direction.y = dist / (collider->getComponent<CBoundingBox>().halfSize.y);

		getComponent<CTransform>().vel = m_direction.normalized() * m_speed;
	
	} if (collider->tag() == "Wall") {
		m_direction.y *= -1;

		getComponent<CTransform>().vel = m_direction.normalized() * m_speed;

	} if (collider->tag() == "Goal") {
		if (collider->name() == "LeftGoal") {
			parent()->getComponent<GameScript>().score(Side::Right);
		}
		else {
			parent()->getComponent<GameScript>().score(Side::Left);
		}
	}
}