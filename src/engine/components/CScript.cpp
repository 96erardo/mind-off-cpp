#include "Components.h"
#include "engine/Entity.h"

Entity* CScript::parent() {
	return m_entity->parent();
}

Entity* CScript::children(const std::string name) {
	return m_entity->children(name);
}

void CScript::setVisible(bool visible) {
	m_entity->setVisible(visible);
}
