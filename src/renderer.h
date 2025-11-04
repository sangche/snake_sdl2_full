
#pragma once
#include "game.h"
#include "audio.h"
#include <SDL2/SDL.h>

class Renderer {
public:
    Renderer();
    ~Renderer();
    bool init();
    void shutdown();
    bool process_input(Game &g);
    void render(const Game &g);
private:
    SDL_Window* window_ = nullptr;
    SDL_Renderer* renderer_ = nullptr;
    Audio audio_;
};
