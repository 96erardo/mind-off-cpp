#include "engine/GameEngine.h"
#include "menu/Scene_Menu.h"
#include "engine/graphics/transitions/Fade.h"

int main()
{
    GameEngine game(sf::Vector2i(320, 180), "assets/config/globals.txt");

    game.changeScene("Menu", new Scene_Menu(&game, "assets/config/menu_scene.yaml"), new Fade(1));

    game.run();
}