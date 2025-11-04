
#include "game.h"
#include <random>
#include <algorithm>

static std::mt19937& rng() {
    static std::mt19937 r((unsigned)std::random_device{}());
    return r;
}

Game::Game(const GameConfig& cfg): cfg_(cfg) {
    reset();
}

void Game::reset() {
    snake_.clear();
    int cx = cfg_.grid_w/2;
    int cy = cfg_.grid_h/2;
    for (int i=0;i<cfg_.initial_length;i++) snake_.push_back({cx - i, cy});
    dir_ = {1,0};
    score_ = 0; level_ = 1; paused_ = false; gameover_ = false; wrap_ = false; acc_ = 0.0;
    obstacles_.clear();
    place_obstacles_for_level();
    spawn_food();
}

void Game::place_obstacles_for_level() {
    obstacles_.clear();
    if (level_ <= 1) return;
    int L = std::min(level_, 10);
    for (int i=0;i<L;i++) {
        int x = 2 + (i*3) % (cfg_.grid_w-4);
        int y = 2 + (i*5) % (cfg_.grid_h-4);
        obstacles_.push_back({x,y});
    }
}

bool Game::occupies(const Vec2& p) const {
    for (auto &s: snake_) if (s.x==p.x && s.y==p.y) return true;
    for (auto &o: obstacles_) if (o.x==p.x && o.y==p.y) return true;
    return false;
}

void Game::spawn_food() {
    std::uniform_int_distribution<int> dx(0, cfg_.grid_w-1);
    std::uniform_int_distribution<int> dy(0, cfg_.grid_h-1);
    for (int t=0;t<1000;t++) {
        Vec2 p{dx(rng()), dy(rng())};
        if (!occupies(p)) { food_ = p; return; }
    }
    food_ = {0,0};
}

void Game::set_dir(int dx, int dy) {
    if (!snake_.empty()) {
        Vec2 head = snake_.front();
        Vec2 neck = snake_.size() > 1 ? snake_[1] : Vec2{head.x - dir_.x, head.y - dir_.y};
        if (head.x + dx == neck.x && head.y + dy == neck.y) return;
    }
    dir_.x = dx; dir_.y = dy;
}

void Game::toggle_pause() { paused_ = !paused_; }
void Game::toggle_wrap() { wrap_ = !wrap_; }
void Game::restart() { reset(); }

void Game::tick() {
    if (paused_ || gameover_) return;
    Vec2 head = snake_.front();
    Vec2 nh{ head.x + dir_.x, head.y + dir_.y };
    if (wrap_) {
        if (nh.x < 0) nh.x = cfg_.grid_w - 1;
        if (nh.x >= cfg_.grid_w) nh.x = 0;
        if (nh.y < 0) nh.y = cfg_.grid_h - 1;
        if (nh.y >= cfg_.grid_h) nh.y = 0;
    } else {
        if (nh.x < 0 || nh.x >= cfg_.grid_w || nh.y < 0 || nh.y >= cfg_.grid_h) {
            gameover_ = true; return;
        }
    }
    for (auto &o: obstacles_) if (o.x==nh.x && o.y==nh.y) { gameover_ = true; return; }
    for (auto &s: snake_) if (s.x==nh.x && s.y==nh.y) { gameover_ = true; return; }

    snake_.push_front(nh);
    if (nh.x == food_.x && nh.y == food_.y) {
        score_ += 10;
        if (score_ / 50 + 1 > level_) {
            level_ = score_ / 50 + 1;
            place_obstacles_for_level();
        }
        spawn_food();
    } else {
        snake_.pop_back();
    }
}

void Game::update_time(double dt) {
    if (paused_ || gameover_) return;
    acc_ += dt;
    double interval = std::max(0.03, cfg_.base_tick - (int)snake_.size() * cfg_.speedup_per_length);
    while (acc_ >= interval) {
        acc_ -= interval;
        tick();
    }
}
