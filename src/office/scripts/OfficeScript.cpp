#include "OfficeScript.h"

OfficeScript::OfficeScript(GameEngine* g, const std::string& commands): 
	CScript(g), 
	m_commandRunner(g->currentScene(), commands) {}

OfficeScript::OfficeScript(GameEngine* g, Scene* s, const std::string& commands) :
	CScript(g),
	m_commandRunner(s, commands) {
}

void OfficeScript::update(float dt) {
	m_commandRunner.update(dt);
}