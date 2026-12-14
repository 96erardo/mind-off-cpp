#include "WarningScript.h"
#include "pong/Scene_Pong.h"
#include "menu/Scene_Menu.h"
#include "engine/GameEngine.h";
#include "engine/graphics/transitions/Fade.h"

WarningScript::WarningScript(GameEngine* game, Entity* entity) : CScript(game, entity) {}

void WarningScript::update(float dt) {
	if (m_game->currentScene()->has("Enter")) {
		m_game->changeScene("Menu", new Scene_Menu(m_game, "assets/config/menu_scene.yaml"), new Fade(1.0f));
	}
}