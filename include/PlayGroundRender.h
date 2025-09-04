#include "Render.h"
#include <SDL2/SDL.h>

// 抽象基类 Render
class PlayGroundRender : public Render {
public:
    SDL_Renderer* renderer;

    PlayGroundRender(SDL_Renderer* ren) : renderer(ren) {}

    void render();
    void clear();
    void draw(const std::string& obj);
    void present();
};