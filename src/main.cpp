
#include "game.h"
#include "renderer.h"
#include <chrono>
#include <thread>

int main(int argc, char** argv) {
    GameConfig cfg;
    Game game(cfg);
    Renderer renderer;
    if (!renderer.init()) return 1;

    bool running = true;
    auto last = std::chrono::high_resolution_clock::now();
    while (running) {
        auto now = std::chrono::high_resolution_clock::now();
        std::chrono::duration<double> dt = now - last;
        last = now;
        running = renderer.process_input(game);
        game.update_time(dt.count());
        renderer.render(game);
        std::this_thread::sleep_for(std::chrono::milliseconds(6));
    }

    renderer.shutdown();
    return 0;
}
