#pragma once

#include <SFML/Graphics.hpp>
#include <cmath>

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

        shape.setRadius(Config::PLAYER_SIZE * Config::minimapScale);
        shape.setOrigin({Config::PLAYER_SIZE * Config::minimapScale, Config::PLAYER_SIZE * Config::minimapScale});
        shape.setPosition({x * Config::minimapScale, y * Config::minimapScale});
        shape.setFillColor(sf::Color::Green);
    }

    // --- Drawing function ---
    void draw(sf::RenderWindow &window) {
        window.draw(shape);

        //Angle line for debugging
        // float rad = angle * (sf::priv::pi / 180.0f);
        //
        // float x = Config::line_length * cos(rad);
        // float y = Config::line_length * sin(rad);
        //
        // sf::Vertex line[] = {
        //     sf::Vertex{{xpos, ypos}, sf::Color::Yellow},
        //     sf::Vertex{{xpos + x, ypos + y}, sf::Color::Yellow}
        // };
        // window.draw(line, 2, sf::PrimitiveType::Lines);
    }

    void move(float dt, Map &map) {
        //Angle change
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Scancode::Right)) {
            angle += Config::ANGULAR_VELOCITY;
            angle = fmod(angle, 360);
        }
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Scancode::Left)) {
            angle -= Config::ANGULAR_VELOCITY;
            angle = fmod(angle, 360);
        }

        //Movement
        xvel = 0;
        yvel = 0;
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Scancode::W)) {
            float rad = angle * (sf::priv::pi / 180.0f);
            yvel = Config::KEYBOARD_VELOCITY * sin(rad);
            xvel = Config::KEYBOARD_VELOCITY * cos(rad);
        }
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Scancode::S)) {
            float rad = angle * (sf::priv::pi / 180.0f);
            yvel = -Config::KEYBOARD_VELOCITY * sin(rad);
            xvel = -Config::KEYBOARD_VELOCITY * cos(rad);
        }
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Scancode::A)) {
            float rad = (angle - 90) * (sf::priv::pi / 180.0f);
            yvel = Config::KEYBOARD_VELOCITY * sin(rad);
            xvel = Config::KEYBOARD_VELOCITY * cos(rad);
        }
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Scancode::D)) {
            float rad = (angle + 90) * (sf::priv::pi / 180.0f);
            yvel = Config::KEYBOARD_VELOCITY * sin(rad);
            xvel = Config::KEYBOARD_VELOCITY * cos(rad);
        }
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Scancode::LShift)) {
            xvel *= 1.75;
            yvel *= 1.75;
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

    void update() {
        shape.setPosition({xpos * Config::minimapScale, ypos * Config::minimapScale});
    }

    // --- Casting Rays ---
    void cast_rays(sf::RenderWindow& window, Map& map) {
        //sf::VertexArray vertices;
        //vertices.setPrimitiveType(sf::PrimitiveType::Triangles);
        //vertices.append({{xpos, ypos}, sf::Color::Yellow});

        sf::VertexArray rays(sf::PrimitiveType::Lines);

        for (int i = -Config::HALF_FOV; i <= Config::HALF_FOV;  i++) {
            float rad = (angle + i) * (sf::priv::pi / 180.0f);
            int mapX = xpos / Config::CELL_SIZE;
            int mapY = ypos / Config::CELL_SIZE;

            float rayDirX = cos(rad);
            float rayDirY = sin(rad);

            float deltaDistX = abs(Config::CELL_SIZE / rayDirX);
            float deltaDistY = abs(Config::CELL_SIZE / rayDirY);

            int stepX = (rayDirX < 0) ? -1 : 1;
            int stepY = (rayDirY < 0) ? -1 : 1;

            float sideDistX;
            if (stepX == 1) {
                sideDistX = ((mapX + 1) * Config::CELL_SIZE - xpos) / rayDirX;
            }
            else {
                sideDistX = (xpos - mapX * Config::CELL_SIZE) / -rayDirX;
            }

            float sideDistY;
            if (stepY == 1) {
                sideDistY = ((mapY + 1) * Config::CELL_SIZE - ypos) / rayDirY;
            }
            else {
                sideDistY = (ypos - mapY * Config::CELL_SIZE) / -rayDirY;
            }

            bool hit = false;
            int side;

            int prevMapX, prevMapY;

            int limit = 0;
            int maxLimit = 50;

            while (!hit && limit < maxLimit) {
                if (sideDistX < sideDistY) {
                    sideDistX += deltaDistX;
                    prevMapX = mapX;
                    prevMapY = mapY;
                    mapX +=  stepX;
                    side = 0;
                }
                else {
                    sideDistY += deltaDistY;
                    prevMapX = mapX;
                    prevMapY = mapY;
                    mapY +=  stepY;
                    side = 1;
                }
                if (map.isWall(prevMapX, prevMapY, mapX, mapY)) {
                    hit = true;
                }
                limit++;
            }

            float perpWallDist;
            if (side == 1) {
                perpWallDist = sideDistY - deltaDistY;
            }
            else {
                perpWallDist = sideDistX - deltaDistX;
            }

            float hitX = xpos + rayDirX * perpWallDist;
            float hitY = ypos + rayDirY * perpWallDist;

            // sf::Vertex line[] = {
            //     sf::Vertex{{xpos, ypos}, sf::Color::Yellow},
            //     sf::Vertex{{hitX, hitY}, sf::Color::Yellow}
            // };
            // window.draw(line, 2, sf::PrimitiveType::Lines);

            rays.append(sf::Vertex{{xpos, ypos}, sf::Color::Yellow});
            rays.append(sf::Vertex{{hitX, hitY}, sf::Color::Yellow});

            draw_rectangle(hitX, hitY, i, window, perpWallDist);
        }
        //window.draw(rays);

    }

    void draw_rectangle(float hitX, float hitY, int i, sf::RenderWindow& window, float perpWallDist) {
        float stepX = Config::WIDTH / Config::FOV;
        float currXpos = stepX * i + Config::WIDTH / 2;

        //float dist_ray = pow((hitX - xpos), 2) + pow((hitY - ypos), 2);
        float ysize = Config::HEIGHT / perpWallDist * 13.f;

        sf::RectangleShape rect;
        rect.setSize({stepX, ysize});
        uint8_t alpha = std::max(0, std::min(255, int(255 / (1 + perpWallDist * 0.05))));
        rect.setFillColor(sf::Color(255, 255, 255, alpha));
        rect.setPosition({currXpos, Config::HEIGHT / 2 - ysize / 2});
        window.draw(rect);
    }
};
