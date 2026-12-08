#include "Game.h"
 
Game::Game()
{
 
}
 
Game::~Game()
{
    Clean();
}
 
void Game::Init(const char* title, int width, int height, bool fullscreen)
{
    SDL_WindowFlags flags = 0;
 
    if (fullscreen)
    {
        flags = SDL_WINDOW_FULLSCREEN;
    }
 
    if (!SDL_Init(SDL_INIT_VIDEO))
    {
        std::cerr << "SDL_Init failed: " << SDL_GetError() << std::endl;
        isRunning = false;
        return;
    }
 
    window = SDL_CreateWindow(title, width, height, flags);
 
    if (!window)
    {
        std::cerr << "SDL_CreateWindow failed: " << SDL_GetError() << std::endl;
        isRunning = false;
        return;
    }
 
    std::cout << "Window created!" << std::endl;
 
    renderer = SDL_CreateRenderer(window, nullptr);
 
    if (!renderer)
    {
        std::cerr << "SDL_CreateRenderer failed: " << SDL_GetError() << std::endl;
        isRunning = false;
        return;
    }
 
    std::cout << "Renderer created!" << std::endl;
    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
 
    isRunning = true;
}
 
void Game::HandleEvents()
{
    SDL_Event event;
 
    while (SDL_PollEvent(&event))
    {
        switch (event.type)
        {
            case SDL_EVENT_QUIT:
                isRunning = false;
                break;
 
            default:
                break;
        }
    }
}
 
void Game::Update()
{
 
}
 
void Game::Render()
{
    SDL_RenderClear(renderer);
 
 
 
    SDL_RenderPresent(renderer);
}
 
void Game::Clean()
{
    if (renderer)
    {
        SDL_DestroyRenderer(renderer);
        renderer = nullptr;
    }
 
    if (window)
    {
        SDL_DestroyWindow(window);
        window = nullptr;
    }
 
    SDL_Quit();
}
 