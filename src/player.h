#pragma once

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
    void draw(sf::RenderWindow &window) {
        window.draw(shape);
    }

    void move(float dt, Map &map) {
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

        // --- Checking Collision With Cell Walls ---
        float newxpos = xpos + xvel * dt;
        float newypos = ypos + yvel * dt;

        int i_index = map.getCellIndex(xpos, ypos);
        int f_index_h = i_index;
        int f_index_v = i_index;
        if (xvel > 0) {
            f_index_h = map.getCellIndex(xpos + xvel * dt + Config::PLAYER_SIZE, ypos);
        } else {
            f_index_h = map.getCellIndex(xpos + xvel * dt - Config::PLAYER_SIZE, ypos);
        }
        //f_index_h = map.getCellIndex(xpos + xvel * dt + Config::PLAYER_SIZE / 2, ypos);
        if (yvel > 0) {
            f_index_v = map.getCellIndex(xpos, ypos + yvel * dt + Config::PLAYER_SIZE);
        } else {
            f_index_v = map.getCellIndex(xpos, ypos + yvel * dt - Config::PLAYER_SIZE);
        }
        //f_index_v = map.getCellIndex(xpos, ypos + yvel * dt + Config::PLAYER_SIZE / 2);
        if (map.getCell(i_index) != map.getCell(f_index_h)) {
            if (newxpos < xpos && map.getCell(i_index)->walls[3]) {
                xvel = 0;
            } else if (newxpos > xpos && map.getCell(i_index)->walls[1]) {
                xvel = 0;
            }
        }
        if (map.getCell(i_index) != map.getCell(f_index_v)) {
            if (newypos < ypos && map.getCell(i_index)->walls[0]) {
                yvel = 0;
            } else if (newypos > ypos && map.getCell(i_index)->walls[2]) {
                yvel = 0;
            }
        }
        xpos += xvel * dt;
        ypos += yvel * dt;

        if (xpos - Config::PLAYER_SIZE < 0) xpos = 0 + Config::PLAYER_SIZE;
        if (xpos + Config::PLAYER_SIZE > Config::WIDTH) xpos = Config::WIDTH - Config::PLAYER_SIZE;
        if (ypos - Config::PLAYER_SIZE < 0) ypos = 0 + Config::PLAYER_SIZE;
        if (ypos + Config::PLAYER_SIZE > Config::HEIGHT) ypos = Config::HEIGHT - Config::PLAYER_SIZE;
    }

    void check_wall_collision(Map &map) {
        //
    }

    void update() {
        shape.setPosition({xpos, ypos});
    }
};
