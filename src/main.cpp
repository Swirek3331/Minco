#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
 
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <random>
#include <vector>

#include "Game.h"
 
const int FPS = 60;
const int frameDelay = 1000 / FPS;

const char *title = "Minco";

Game *game = nullptr;

int main()
{
    game = new Game();

    game->Init(title, 800, 600, false);

    while (game->Running())
    {
        game->HandleEvents();
        game->Update();
        game->Render();
    }

    delete game;
    return 0;
}