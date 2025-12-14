#pragma once

#include <SFML/Graphics.hpp>

#include "config.h"

class Window {
private:
    sf::RenderWindow window;

public:
    Window() {
        window = window(sf::VideoMode({Config::WIDTH, Config::HEIGHT}), "RayCasting");
    }
};