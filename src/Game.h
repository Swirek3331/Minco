#ifndef Game_hpp
#define Game_hpp
 
#include <SDL3/SDL.h>
#include <iostream>
 
class Game
{
    public:
        Game();
        ~Game();
 
        void Init(const char* title, int width, int height, bool fullscreen);
 
        void HandleEvents();
        void Update();
        void Render();
        void Clean();
 
        bool Running() const { return isRunning; }
 
    private:
        bool isRunning = false;
        SDL_Window *window = nullptr;
        SDL_Renderer *renderer = nullptr;
};
 
#endif
 