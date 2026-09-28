#include "MenuScript.h"
#include "GameEngine.h"
#include "../office/Scene_Office.h"
#include "graphics/transitions/Fade.h"

void MenuScript::update() {
	if (game()->currentScene()->has("Enter")) {
		game()->changeScene(
			"Office Scene",
			new Scene_Office(
				game(), 
				"assets/config/first_scene.txt",
				"assets/config/first_scene.script.txt"
			),
			new Fade(2)
		);
	}
}
