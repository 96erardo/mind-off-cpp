#include "MenuScript.h"
#include "engine/GameEngine.h"
#include "engine/graphics/transitions/Fade.h"
#include "office/Scene_Office.h"

MenuScript::MenuScript(GameEngine* g, Entity* e) : CScript(g, e) {}

void MenuScript::update(float dt) {
	if (game()->currentScene()->has("Enter")) {
		game()->changeScene(
			"Office Scene",
			new Scene_Office(
				game(), 
				"assets/config/office_start_scene.yaml"
			),
			new Fade(2)
		);
	}
}
