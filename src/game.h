
#pragma once
#include <deque>
#include <vector>

struct Vec2 { int x=0, y=0; };
struct GameConfig {
    int grid_w = 20;
    int grid_h = 20;
    int initial_length = 4;
    double base_tick = 0.18;
    double speedup_per_length = 0.0035;
};

class Game {
public:
    Game(const GameConfig& cfg);
    void reset();
    void tick(); // moves one step
    void update_time(double dt); // accumulates time and ticks when needed

    // inputs
    void set_dir(int dx, int dy);
    void toggle_pause();
    void toggle_wrap();
    void restart();

    // getters
    const std::deque<Vec2>& snake() const { return snake_; }
    Vec2 food() const { return food_; }
    const std::vector<Vec2>& obstacles() const { return obstacles_; }
    int score() const { return score_; }
    int level() const { return level_; }
    bool paused() const { return paused_; }
    bool game_over() const { return gameover_; }
    bool wrap() const { return wrap_; }
    int grid_w() const { return cfg_.grid_w; }
    int grid_h() const { return cfg_.grid_h; }
private:
    GameConfig cfg_;
    std::deque<Vec2> snake_;
    Vec2 dir_{1,0};
    Vec2 food_{0,0};
    std::vector<Vec2> obstacles_;
    int score_ = 0;
    int level_ = 1;
    bool paused_ = false;
    bool gameover_ = false;
    bool wrap_ = false;
    double acc_ = 0.0;

    void spawn_food();
    bool occupies(const Vec2& p) const;
    void place_obstacles_for_level();
};
