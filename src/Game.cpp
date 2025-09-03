#include <SDL2/SDL.h>
#include <iostream>
#include "Game.h"

// 小球结构体
struct Ball {
    int x, y;       // 位置
    int radius;     // 半径
    int speedX;     // 水平速度
    int speedY;     // 垂直速度
};

// 绘制圆形函数
void DrawCircle(SDL_Renderer* renderer, int centerX, int centerY, int radius) {
    for (int w = 0; w < radius * 2; w++) {
        for (int h = 0; h < radius * 2; h++) {
            int dx = radius - w;
            int dy = radius - h;
            if ((dx*dx + dy*dy) <= (radius * radius)) {
                SDL_RenderDrawPoint(renderer, centerX + dx, centerY + dy);
            }
        }
    }
}

void Game::run() {

    SDL_Window* window = this->InitWindow();
    SDL_Renderer* renderer = this->InitRenderer(window);

    // 初始化小球
    Ball ball = {WINDOW_WIDTH / 2, WINDOW_HEIGHT / 2, 25, 0, 0};

    bool running = true;
    SDL_Event event;

    while (running) {
        // 处理事件
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) running = false;
            if (event.type == SDL_KEYDOWN) {
                switch (event.key.keysym.sym) {
                    case SDLK_LEFT:  ball.speedX = -5; break;
                    case SDLK_RIGHT: ball.speedX = 5;  break;
                    case SDLK_UP:    ball.speedY = -5; break;
                    case SDLK_DOWN:  ball.speedY = 5;  break;
                }
            }
            if (event.type == SDL_KEYUP) {
                switch (event.key.keysym.sym) {
                    case SDLK_LEFT:
                    case SDLK_RIGHT: ball.speedX = 0; break;
                    case SDLK_UP:
                    case SDLK_DOWN:  ball.speedY = 0; break;
                }
            }
        }

        // 更新小球位置
        ball.x += ball.speedX;
        ball.y += ball.speedY;

        // 边界检测
        if (ball.x - ball.radius < 0) ball.x = ball.radius;
        if (ball.x + ball.radius > WINDOW_WIDTH) ball.x = WINDOW_WIDTH - ball.radius;
        if (ball.y - ball.radius < 0) ball.y = ball.radius;
        if (ball.y + ball.radius > WINDOW_HEIGHT) ball.y = WINDOW_HEIGHT - ball.radius;

        // 渲染背景
        SDL_SetRenderDrawColor(renderer, 50, 150, 200, 255); // 蓝色背景
        SDL_RenderClear(renderer);

        // 渲染小球
        SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255); // 红色小球
        DrawCircle(renderer, ball.x, ball.y, ball.radius);

        // 更新屏幕
        SDL_RenderPresent(renderer);

        SDL_Delay(16); // ~60 FPS
    }

    // 清理资源
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
}

SDL_Window * Game::InitWindow() {
    if (SDL_Init(SDL_INIT_VIDEO) < 0) {
        std::cout << "SDL 初始化失败: " << SDL_GetError() << std::endl;
    }

    SDL_Window *window =  SDL_CreateWindow(this->NAME.c_str(),
        SDL_WINDOWPOS_CENTERED,
        SDL_WINDOWPOS_CENTERED,
        WINDOW_WIDTH, WINDOW_HEIGHT,
        SDL_WINDOW_SHOWN);
    
    if (!window) {
        std::cout << "创建窗口失败: " << SDL_GetError() << std::endl;
        SDL_Quit();
    }

    return window;
}

SDL_Renderer* Game::InitRenderer(SDL_Window* window) {
    SDL_Renderer* renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
    if (!renderer) {
        std::cout << "创建渲染器失败: " << SDL_GetError() << std::endl;
        SDL_DestroyWindow(window);
        SDL_Quit();
    }
    return renderer;
}