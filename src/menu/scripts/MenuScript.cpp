#include "MenuScript.h"
#include "engine/GameEngine.h"
#include "engine/graphics/transitions/Fade.h"
#include "office/Scene_Office.h"

void MenuScript::update(float dt) {
	if (game()->currentScene()->has("Enter")) {
		game()->changeScene(
			"Office Scene",
			new Scene_Office(
				game(), 
				"assets/config/office_start_scene.yaml",
				"assets/config/first_scene.script.txt"
			),
			new Fade(2)
		);
	}
}
