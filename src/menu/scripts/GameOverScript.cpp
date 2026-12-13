#include "GameOverScript.h"
#include "pong/Scene_Pong.h"
#include "menu/Scene_Menu.h"
#include "engine/GameEngine.h";
#include "engine/graphics/transitions/Fade.h"

GameOverScript::GameOverScript (GameEngine* game, Entity* entity): CScript(game, entity) {}

void GameOverScript::update (float dt) {
	if (m_game->currentScene()->has("Retry")) {
		m_game->changeScene("Pong", new Scene_Pong(m_game, "assets/config/pong_scene.yaml"), new Fade(1.0f));
	}
	else if (m_game->currentScene()->has("Cancel")) {
		m_game->changeScene("Menu", new Scene_Menu(m_game, "assets/config/menu_scene.yaml"), new Fade(1.0f));
	}
}