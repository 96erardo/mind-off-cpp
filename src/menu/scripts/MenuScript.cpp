#include "MenuScript.h"
#include "../Scene_Menu.h"
#include "GameEngine.h"
#include "graphics/transitions/Fade.h"

void MenuScript::update() {
	if (game()->currentScene()->has("Enter")) {
		game()->changeScene(
			"Menu Scene",
			new Scene_Menu(game(), "assets/config/globals.txt"),
			new Fade(2)
		);
	}
}
