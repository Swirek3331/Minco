#ifndef AssetManager_hpp
#define AssetManager_hpp

#include <iostream>
#include <SDL3/SDL.h>

class AssetManager
{
    public:
        static SDL_Texture* LoadTexture(const char* filePath, SDL_Renderer* renderer);
};

#endif