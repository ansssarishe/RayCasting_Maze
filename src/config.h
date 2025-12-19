#pragma once

namespace Config {
    const int WIDTH = 800;
    const int HEIGHT = 600;
    constexpr int FPS = 60;

    const float PLAYER_SIZE = 20;
    const float KEYBOARD_VELOCITY = 100;

    const int CELL_SIZE = 50;
    const int COLUMNS = WIDTH / CELL_SIZE;
    const int ROWS = HEIGHT / CELL_SIZE;
}