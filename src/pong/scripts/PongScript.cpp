#include "PongScript.h"

PongScript::PongScript(GameEngine* g, const std::string& commands): CScript(g), m_commandRunner(g->currentScene(), commands) {

}

PongScript::PongScript(GameEngine* g, Scene* s, const std::string& commands): CScript(g), m_commandRunner(s, commands) {

}

void PongScript::update(float dt) {
	m_commandRunner.update(dt);
}