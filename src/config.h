#pragma once

namespace Config {
    const int WIDTH = 800;
    const int HEIGHT = 600;
    constexpr int FPS = 60;
    const float minimapScale = 0.3;

    const float PLAYER_SIZE = 10;
    const float KEYBOARD_VELOCITY = 100;

    const int CELL_SIZE = 50;
    const int COLUMNS = WIDTH / CELL_SIZE;
    const int ROWS = HEIGHT / CELL_SIZE;

    const float line_length = 150;
    const float ANGULAR_VELOCITY = 2.6;
    const float FOV = 90;
    const float HALF_FOV = FOV / 2;
}