#include "Physics.h"
#include "components/Components.h"

sf::Vector2f Physics::GetOverlap(Entity* a, Entity* b) const {
	float dx = abs(a->getComponent<CTransform>().pos.x - b->getComponent<CTransform>().pos.x);
	float dy = abs(a->getComponent<CTransform>().pos.y - b->getComponent<CTransform>().pos.y);
	float xo = a->getComponent<CBoundingBox>().halfSize.x + b->getComponent<CBoundingBox>().halfSize.x;
	float yo = a->getComponent<CBoundingBox>().halfSize.y + b->getComponent<CBoundingBox>().halfSize.y;

	return sf::Vector2f(xo - dx, yo - dy);
}

sf::Vector2f Physics::GetPreviousOverlap(Entity* a, Entity* b) const {
	float dx = abs(a->getComponent<CTransform>().prevPos.x - b->getComponent<CTransform>().prevPos.x);
	float dy = abs(a->getComponent<CTransform>().prevPos.y - b->getComponent<CTransform>().prevPos.y);
	float xo = a->getComponent<CBoundingBox>().halfSize.x + b->getComponent<CBoundingBox>().halfSize.x;
	float yo = a->getComponent<CBoundingBox>().halfSize.y + b->getComponent<CBoundingBox>().halfSize.y;

	return sf::Vector2f(xo - dx, yo - dy);
}