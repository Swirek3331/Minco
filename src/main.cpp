#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
 
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <random>
#include <vector>

#include "Game.h"
 
Game *game = nullptr;

int main()
{
    game = new Game();

    game->Init("Minco", 800, 600, false);

    while (game->Running())
    {
        game->HandleEvents();
        game->Update();
        game->Render();
    }

    delete game;
    return 0;
}