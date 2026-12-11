#include "PongScript.h"

PongScript::PongScript(GameEngine* g, Entity* e, const std::string& commands): CScript(g,e), m_commandRunner(g->currentScene(), commands) {

}

PongScript::PongScript(GameEngine* g, Entity* e, Scene* s, const std::string& commands): CScript(g,e), m_commandRunner(s, commands) {

}

void PongScript::update(float dt) {
	m_commandRunner.update(dt);
}