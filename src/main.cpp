#include "engine/GameEngine.h"
#include "pong/Scene_Pong.h"
#include "engine/graphics/transitions/Fade.h"

int main()
{
    GameEngine game(sf::Vector2f(320.0f, 180.0f), "assets/config/globals.txt");

    game.changeScene("Menu", new Scene_Pong(&game, "assets/config/pong_scene.yaml"), new Fade(1));

    game.run();
}