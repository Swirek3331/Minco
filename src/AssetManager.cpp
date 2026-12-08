#include "AssetManager.h"

SDL_Texture* LoadTexture(const char* filePath, SDL_Renderer* renderer)
{
    SDL_Surface* surface = SDL_LoadPNG(filePath);
    if (!surface)
    {
        std::cerr << "Failed to load surface: " << SDL_GetError() << std::endl;
        surface = SDL_LoadBMP("assets/textures/default.png");
    }

    SDL_Texture* texture = SDL_CreateTextureFromSurface(renderer, surface);
    SDL_DestroySurface(surface);

    if (!texture)
    {
        std::cerr << "Failed to create texture: " << SDL_GetError() << std::endl;
        return nullptr;
    }

    return texture;
}