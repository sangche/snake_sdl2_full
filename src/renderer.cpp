
#include "renderer.h"
#include <SDL2/SDL_ttf.h>
#include <iostream>
#include <sstream>

Renderer::Renderer() {}
Renderer::~Renderer() { shutdown(); }

bool Renderer::init() {
    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO | SDL_INIT_TIMER) != 0) {
        std::cerr << "SDL_Init Error: " << SDL_GetError() << std::endl; return false;
    }
    window_ = SDL_CreateWindow("Snake SDL2 Full", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, 800, 640, SDL_WINDOW_SHOWN);
    if (!window_) { std::cerr << "CreateWindow failed: " << SDL_GetError() << std::endl; return false; }
    renderer_ = SDL_CreateRenderer(window_, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
    if (!renderer_) { std::cerr << "CreateRenderer failed: " << SDL_GetError() << std::endl; return false; }

    if (TTF_Init() == 0) {
        if (SDL_RWFromFile("assets/Roboto-Regular.ttf", "rb") == nullptr) {
            std::cerr << "Note: font not found in assets/. Text will be minimal.\n";
        }
    } else {
        std::cerr << "TTF_Init failed: " << TTF_GetError() << std::endl;
    }

    if (!audio_.init()) std::cerr << "Audio init failed (continuing without sound)\n";
    return true;
}

void Renderer::shutdown() {
    audio_.cleanup();
    if (renderer_) SDL_DestroyRenderer(renderer_);
    if (window_) SDL_DestroyWindow(window_);
    TTF_Quit();
    SDL_Quit();
}

bool Renderer::process_input(Game &g) {
    SDL_Event e;
    while (SDL_PollEvent(&e)) {
        if (e.type == SDL_QUIT) return false;
        if (e.type == SDL_KEYDOWN) {
            switch (e.key.keysym.sym) {
                case SDLK_UP: g.set_dir(0,-1); break;
                case SDLK_DOWN: g.set_dir(0,1); break;
                case SDLK_LEFT: g.set_dir(-1,0); break;
                case SDLK_RIGHT: g.set_dir(1,0); break;
                case SDLK_SPACE: g.toggle_pause(); break;
                case SDLK_c: g.toggle_wrap(); break;
                case SDLK_r: g.restart(); break;
                case SDLK_q: return false;
                default: break;
            }
        }
    }
    return true;
}

void Renderer::render(const Game &g) {
    int grid_w = g.grid_w();
    int grid_h = g.grid_h();
    int cell = 28;
    int win_w = grid_w * cell + 220;
    int win_h = grid_h * cell;

    SDL_SetRenderDrawColor(renderer_, 18,18,18,255);
    SDL_RenderClear(renderer_);

    for (int y=0;y<grid_h;y++) for (int x=0;x<grid_w;x++) {
        SDL_Rect r{ x*cell, y*cell, cell-2, cell-2 };
        SDL_SetRenderDrawColor(renderer_, 28,28,28,255);
        SDL_RenderFillRect(renderer_, &r);
    }

    Vec2 f = g.food();
    SDL_Rect fr{ f.x*cell, f.y*cell, cell-2, cell-2 };
    SDL_SetRenderDrawColor(renderer_, 220,60,60,255);
    SDL_RenderFillRect(renderer_, &fr);

    for (auto &o : g.obstacles()) {
        SDL_Rect orc{ o.x*cell, o.y*cell, cell-2, cell-2 };
        SDL_SetRenderDrawColor(renderer_, 100,100,100,255);
        SDL_RenderFillRect(renderer_, &orc);
    }

    bool head = true;
    for (auto &s : g.snake()) {
        SDL_Rect sr{ s.x*cell, s.y*cell, cell-2, cell-2 };
        if (head) SDL_SetRenderDrawColor(renderer_, 120,200,80,255);
        else SDL_SetRenderDrawColor(renderer_, 60,150,60,255);
        SDL_RenderFillRect(renderer_, &sr);
        head = false;
    }

    int sx = grid_w * cell + 10;
    SDL_Rect panel{ sx, 10, 200, win_h - 20 };
    SDL_SetRenderDrawColor(renderer_, 22,22,22,255);
    SDL_RenderFillRect(renderer_, &panel);

    std::ostringstream oss;
    oss << "Score: " << g.score() << "  Level: " << g.level() << (g.paused() ? "  [PAUSED]" : "") << (g.wrap() ? "  [WRAP]" : "");
    std::string info = oss.str();
    // Mirror to stdout for convenience (since TTF font might be missing)
    std::cout << "\r" << info << std::flush;

    SDL_RenderPresent(renderer_);
}
