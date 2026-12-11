#include "Physics.h"
#include "components/Components.h"

sf::Vector2f Physics::GetOverlap(Entity* a, Entity* b) const {
	sf::Vector2f aCenter (
		a->getComponent<CTransform>().pos.x + (a->getComponent<CBoundingBox>().halfSize.x),
		a->getComponent<CTransform>().pos.y + (a->getComponent<CBoundingBox>().halfSize.y)
	);

	sf::Vector2f bCenter(
		b->getComponent<CTransform>().pos.x + (b->getComponent<CBoundingBox>().halfSize.x),
		b->getComponent<CTransform>().pos.y + (b->getComponent<CBoundingBox>().halfSize.y)
	);

	float dx = abs(aCenter.x - bCenter.x);
	float dy = abs(aCenter.y - bCenter.y);
	float xo = a->getComponent<CBoundingBox>().halfSize.x + b->getComponent<CBoundingBox>().halfSize.x;
	float yo = a->getComponent<CBoundingBox>().halfSize.y + b->getComponent<CBoundingBox>().halfSize.y;

	return sf::Vector2f(xo - dx, yo - dy);
}

sf::Vector2f Physics::GetPreviousOverlap(Entity* a, Entity* b) const {
	sf::Vector2f aCenter(
		a->getComponent<CTransform>().prevPos.x + (a->getComponent<CBoundingBox>().halfSize.x),
		a->getComponent<CTransform>().prevPos.y + (a->getComponent<CBoundingBox>().halfSize.y)
	);

	sf::Vector2f bCenter(
		b->getComponent<CTransform>().prevPos.x + (b->getComponent<CBoundingBox>().halfSize.x),
		b->getComponent<CTransform>().prevPos.y + (b->getComponent<CBoundingBox>().halfSize.y)
	);

	float dx = abs(aCenter.x - bCenter.x);
	float dy = abs(aCenter.y - bCenter.y);
	float xo = a->getComponent<CBoundingBox>().halfSize.x + b->getComponent<CBoundingBox>().halfSize.x;
	float yo = a->getComponent<CBoundingBox>().halfSize.y + b->getComponent<CBoundingBox>().halfSize.y;

	return sf::Vector2f(xo - dx, yo - dy);
}