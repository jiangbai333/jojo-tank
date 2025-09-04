#include <SDL2/SDL.h>
#include <iostream>
#include "PlayGroundRender.h"


void PlayGroundRender::render() {
    SDL_SetRenderDrawColor(this->renderer, 50, 150, 200, 255); // 蓝色背景
    SDL_RenderClear(this->renderer);
}

void PlayGroundRender::clear() {

}

void PlayGroundRender::draw(const std::string& obj) {

}

void PlayGroundRender::present() {

}