
#include "audio.h"
#include <SDL2/SDL.h>
#include <SDL2/SDL_mixer.h>
#include <iostream>

static Mix_Chunk* ch_eat = nullptr;
static Mix_Chunk* ch_crash = nullptr;
static Mix_Chunk* ch_level = nullptr;

Audio::Audio() {}
Audio::~Audio() { cleanup(); }

bool Audio::init() {
    if (SDL_InitSubSystem(SDL_INIT_AUDIO) < 0) {
        std::cerr << "SDL audio init failed: " << SDL_GetError() << std::endl;
        return false;
    }
    if (Mix_OpenAudio(44100, MIX_DEFAULT_FORMAT, 2, 2048) < 0) {
        std::cerr << "Mix_OpenAudio failed: " << Mix_GetError() << std::endl;
        return false;
    }
    ch_eat = Mix_LoadWAV("assets/eat.wav");
    ch_crash = Mix_LoadWAV("assets/crash.wav");
    ch_level = Mix_LoadWAV("assets/levelup.wav");
    if (!ch_eat) std::cerr << "Warning: eat.wav not loaded\n";
    if (!ch_crash) std::cerr << "Warning: crash.wav not loaded\n";
    if (!ch_level) std::cerr << "Warning: levelup.wav not loaded\n";
    return true;
}

void Audio::play_eat() { if (ch_eat) Mix_PlayChannel(-1, ch_eat, 0); }
void Audio::play_crash(){ if (ch_crash) Mix_PlayChannel(-1, ch_crash, 0); }
void Audio::play_levelup(){ if (ch_level) Mix_PlayChannel(-1, ch_level, 0); }

void Audio::cleanup() {
    if (ch_eat) { Mix_FreeChunk(ch_eat); ch_eat = nullptr; }
    if (ch_crash) { Mix_FreeChunk(ch_crash); ch_crash = nullptr; }
    if (ch_level) { Mix_FreeChunk(ch_level); ch_level = nullptr; }
    Mix_CloseAudio();
    SDL_QuitSubSystem(SDL_INIT_AUDIO);
}
