#pragma once
#include <SDL2/SDL.h>

class Game {
public:
    int WINDOW_WIDTH;
    int WINDOW_HEIGHT;
    std::string NAME;
    
    Game() : WINDOW_WIDTH(800), WINDOW_HEIGHT(600), NAME("tank") {};

    void run();
    SDL_Window* InitWindow();
    SDL_Renderer* InitRenderer(SDL_Window* window);
};