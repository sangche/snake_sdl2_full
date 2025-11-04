
Snake SDL2 Full - split project
-------------------------------

Files created:
- CMakeLists.txt
- src/ (game.h, game.cpp, renderer.h, renderer.cpp, audio.h, audio.cpp, main.cpp)
- assets/ (eat.wav, crash.wav, levelup.wav)
- .vscode/tasks.json, launch.json

Build prerequisites on Ubuntu:
sudo apt update
sudo apt install -y build-essential cmake libsdl2-dev libsdl2-mixer-dev libsdl2-ttf-dev pkg-config

Build & run:
mkdir build
cd build
cmake ..
cmake --build . --config Release
./snake

Notes:
- SDL_ttf text rendering requires a TTF font file. Place a font like 'Roboto-Regular.ttf' in assets/ for nicer on-screen text. If absent, the game still runs with basic UI.
- Controls: Arrow keys to move, Space to pause, C to toggle wrap mode, R to restart, Q to quit.
- The game includes obstacles and simple level progression.
