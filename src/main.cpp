#include "engine/GameEngine.h"
#include "menu/Scene_Menu.h"

int main()
{
    GameEngine game(sf::Vector2i(800, 480), "assets/config/globals.txt");

    Scene_Menu menu(&game, "assets/config/globals.txt");

    game.changeScene("Menu", &menu);

    game.run();
}