#include <iostream>
#include "Entity.h"

Entity::Entity(size_t id, const std::string& tag, const std::string& name) : m_id(id), m_tag(tag), m_name(name), m_components{} {

};

Entity::Entity(size_t id, const std::string& tag) : m_id(id), m_tag(tag), m_components{} {

};

Entity::~Entity() {
	std::cout << "Entity " << m_tag << " destroyed" << std::endl;
}

size_t Entity::id() const {
	return m_id;
}

const std::string& Entity::name() const {
	return m_name;
}

const std::string& Entity::tag() const {
	return m_tag;
}

void Entity::setParent(Entity* e) {
	m_parent = e;
}

void Entity::addChildren(Entity* e) {
	m_children.push_back(e);
}

Entity* Entity::parent() {
	return m_parent;
}

Entity* Entity::children(const std::string& name) {
	for (auto& children : m_children) {
		if (children->name() == name) {
			return children;
		}
	}
	
	throw "Could not find children";
}

bool Entity::isActive() const {
	return m_active;
}

void Entity::destroy() {
	m_active = false;
}

bool Entity::isVisible() const {
	return m_visible;
}

void Entity::setVisible(bool visible) {
	m_visible = visible;

	for (auto& children : m_children) {
		children->setVisible(visible);
	}
}