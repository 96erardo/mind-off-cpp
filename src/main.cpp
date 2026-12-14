#include "engine/GameEngine.h"
#include "menu/Scene_Menu.h"
#include "engine/graphics/transitions/Fade.h"

int main()
{
    GameEngine game(sf::Vector2f(320.0f, 180.0f), "assets/config/globals.txt");

    game.changeScene("Office", new Scene_Menu(&game, "assets/config/game_over_scene.yaml"), new Fade(1));

    game.run();
}