#include "Scene.h"

Entity* Scene::addEntity(const std::string& tag, const std::string& name, bool immediately) {
	return m_entities.addEntity(tag, name, immediately);
}

Entity* Scene::getEntity(const std::string& name) {
	return m_entities.find(name);
}

Scene::~Scene () {
	std::cout << "Scene Destroyed" << std::endl;
}

void Scene::set (const std::string& action, bool value) {
	m_actionMap.insert_or_assign(action, value);
}

bool Scene::has(const std::string& action) {
	auto it = m_actionMap.find(action);

	return it != m_actionMap.end() && it->second == true;
}

bool Scene::pressed(const std::string& action) {
	return m_actionMap.at(action) || false;
}

void Scene::registerBinding(sf::Keyboard::Key code, const std::string& name) {
	m_bindings.insert_or_assign(code, name);
}

const Bindings& Scene::getBindings() const {
	return m_bindings;
}