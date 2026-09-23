#include "engine/GameEngine.h"
#include "menu/Scene_Menu.h"
#include "graphics/transitions/Fade.h"

int main()
{
    GameEngine game(sf::Vector2i(320, 180), "assets/config/globals.txt");

    game.changeScene("Menu", new Scene_Menu(&game, "assets/config/globals.txt"), new Fade(1));

    game.run();
}