#pragma once

#include <SFML/System.hpp>
#include <SFML/Graphics.hpp>

#include "config.h"
#include "map.h"


class Player {
private:
    float angle = 0;

    float xpos, ypos;
    float xvel = 0, yvel = 0;
    sf::CircleShape shape;
public:

    // --- Initialization ---
    Player(float x, float y) {
        xpos = x;
        ypos = y;

        shape.setRadius(Config::PLAYER_SIZE);
        shape.setOrigin({Config::PLAYER_SIZE, Config::PLAYER_SIZE});
        shape.setPosition({x, y});
        shape.setFillColor(sf::Color::Green);
    }

    // --- Drawing function ---
    void draw(sf::RenderWindow& window) {
        window.draw(shape);
    }

    void move(float dt, Map& map) {

        xvel = 0;
        yvel = 0;
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Scancode::W)) {
            yvel = -Config::KEYBOARD_VELOCITY;
        }
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Scancode::S)) {
            yvel = Config::KEYBOARD_VELOCITY;
        }
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Scancode::A)) {
            xvel = -Config::KEYBOARD_VELOCITY;
        }
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Scancode::D)) {
            xvel = Config::KEYBOARD_VELOCITY;
        }

        int firstIndex = map.getCellIndex(xpos, ypos);
        int secondIndex = map.getCellIndex(xpos + xvel * dt, ypos + yvel * dt);

        if (!isWall(map.getCell(firstIndex), map.getCell(secondIndex))) {
        xpos += xvel * dt;
        ypos += yvel * dt;
        }

        if (xpos - Config::PLAYER_SIZE < 0) xpos = 0 + Config::PLAYER_SIZE;
        if (xpos + Config::PLAYER_SIZE > Config::WIDTH) xpos = Config::WIDTH - Config::PLAYER_SIZE;
        if (ypos - Config::PLAYER_SIZE < 0) ypos = 0 + Config::PLAYER_SIZE;
        if (ypos + Config::PLAYER_SIZE > Config::HEIGHT) ypos = Config::HEIGHT - Config::PLAYER_SIZE;
    }

    void check_wall_collision(Map& map) {
        //
    }

    void update() {
        shape.setPosition({xpos, ypos});
    }

};
