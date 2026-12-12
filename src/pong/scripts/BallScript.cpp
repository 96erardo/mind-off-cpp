#include "BallScript.h"
#include "engine/Entity.h";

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
			
			m_direction.x = -1.0f;
			m_direction.y = 0.0f;
			
			getComponent<CTransform>().vel = m_direction.normalized() * m_speed;
		}
	}	
	else if (m_status == BallStatus::Playing) {

	}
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
	}

	std::cout << "Collided with " << collider->name() << std::endl;
}