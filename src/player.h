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
        if (xvel != 0) {
            float newxpos = xpos + xvel * dt;

            float edgeX = (xvel > 0) ? newxpos + Config::PLAYER_SIZE : newxpos - Config::PLAYER_SIZE;
            int wallIndex = (xvel > 0) ? 1 : 3;

            int next_top = map.getCellIndex(edgeX, ypos - Config::PLAYER_SIZE);
            int next_bottom = map.getCellIndex(edgeX, ypos + Config::PLAYER_SIZE);

            int curr_top = map.getCellIndex((xvel > 0) ? xpos + Config::PLAYER_SIZE : xpos - Config::PLAYER_SIZE, ypos - Config::PLAYER_SIZE);
            int curr_bottom = map.getCellIndex((xvel > 0) ? xpos + Config::PLAYER_SIZE : xpos - Config::PLAYER_SIZE, ypos + Config::PLAYER_SIZE);

            bool collision = false;
            if (next_top != curr_top && map.getCell(curr_top)->walls[wallIndex]) collision = true;
            if (next_bottom != curr_bottom && map.getCell(curr_bottom)->walls[wallIndex]) collision = true;

            if (next_top != next_bottom && map.getCell(next_bottom)->walls[0]) collision = true;

            if (collision) xvel = 0;
            else xpos = newxpos;
        }

        if (yvel != 0) {
            float newypos = ypos + yvel * dt;

            float edgeY = (yvel > 0) ? newypos + Config::PLAYER_SIZE : newypos - Config::PLAYER_SIZE;
            int wallIndex = (yvel > 0) ? 2 : 0;

            int next_left = map.getCellIndex(xpos - Config::PLAYER_SIZE, edgeY);
            int next_right = map.getCellIndex(xpos + Config::PLAYER_SIZE, edgeY);

            int curr_left = map.getCellIndex(xpos - Config::PLAYER_SIZE, (yvel > 0) ? ypos + Config::PLAYER_SIZE : ypos - Config::PLAYER_SIZE);
            int curr_right = map.getCellIndex(xpos + Config::PLAYER_SIZE, (yvel > 0) ? ypos + Config::PLAYER_SIZE : ypos - Config::PLAYER_SIZE);

            bool collision = false;
            if (next_left != curr_left && map.getCell(curr_left)->walls[wallIndex]) collision = true;
            if (next_right != curr_right && map.getCell(curr_right)->walls[wallIndex]) collision = true;

            if (next_right != next_left && map.getCell(next_left)->walls[1]) collision = true;

            if (collision) yvel = 0;
            else ypos = newypos;
        }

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
