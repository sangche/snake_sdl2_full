
#pragma once
class Audio {
public:
    Audio();
    ~Audio();
    bool init();
    void play_eat();
    void play_crash();
    void play_levelup();
    void cleanup();
};
