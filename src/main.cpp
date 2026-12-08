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
const int UPS = 60;
const Uint64 FRAME_DELAY = 1000 / FPS;
const Uint64 UPDATE_INTERVAL = 1000 / UPS;
 
constexpr const char* WINDOW_TITLE = "Minco";
const int WINDOW_WIDTH = 800;
const int WINDOW_HEIGHT = 600;
 
Game *game = nullptr;
 
int main(int, char*[])
{
    Uint64 frameStart;
    Uint64 previousTime = SDL_GetTicks();
    Uint64 accumulator = 0;
 
    game = new Game();
 
    game->Init(WINDOW_TITLE, WINDOW_WIDTH, WINDOW_HEIGHT, false);
 
    if (!game->Running())
    {
        delete game;
        return 1;
    }
 
    while (game->Running())
    {
        frameStart = SDL_GetTicks();
        Uint64 elapsed = frameStart - previousTime;
        previousTime = frameStart;
        accumulator += elapsed;
 
        game->HandleEvents();
 
        while (accumulator >= UPDATE_INTERVAL)
        {
            game->Update();
            accumulator -= UPDATE_INTERVAL;
        }
 
        game->Render();
 
        Uint64 frameTime = SDL_GetTicks() - frameStart;
        if (frameTime < FRAME_DELAY)
        {
            SDL_Delay(FRAME_DELAY - frameTime);
        }
    }
 
    delete game;
    return 0;
}