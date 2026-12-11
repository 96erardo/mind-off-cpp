#include "OfficeScript.h"
#include "pong/Scene_Pong.h"
#include "engine/graphics/transitions/Fade.h"

OfficeScript::OfficeScript(GameEngine* g, Entity* e, const std::string& commands) :
	CScript(g,e), m_commandRunner(g->currentScene(), commands) {
}

OfficeScript::OfficeScript(GameEngine* g, Entity* e, Scene* s, const std::string& commands) :
	CScript(g, e),
	m_commandRunner(s, commands) {
}

void OfficeScript::update(float dt) {
	m_commandRunner.update(dt);

	if (m_commandRunner.isFinished()) {
		m_game->changeScene("Pong", new Scene_Pong(m_game, "assets/config/pong_scene.yaml"), new Fade(1));
	}
}