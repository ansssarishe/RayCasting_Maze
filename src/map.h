#pragma once

#include <vector>
#include <stack>
#include <random>
#include <chrono>
#include <SFML/Graphics.hpp>

#include "config.h"

struct Cell {
    int row;
    int col;

    //Cell* current = nullptr; // pointer for generator

    bool visited = false; // flag for generator
    bool walls[4] = {true, true, true, true};
};

class Map {
private:
    std::vector<Cell> grid;
    std::stack<Cell*> stack; // for backtracking

    std::mt19937 rng;

    Cell* current = nullptr;

    static int getIndex(int i, int j) {
        if (i < 0 || i > Config::COLUMNS - 1) return -1;
        if (j < 0 || j > Config::ROWS - 1) return -1;

        return j * Config::COLUMNS + i;
    }

public:
    Map() {
        rng.seed(std::chrono::high_resolution_clock::now().time_since_epoch().count());

        grid.reserve(Config::ROWS * Config::COLUMNS);

        // filling the map with squares for now
        for (int i = 0; i < Config::ROWS; i++) {
            for (int j = 0; j < Config::COLUMNS; j++) {
                grid.push_back({i, j});
            }
        }

        current = &grid[0];
        current->visited = true;
        stack.push(current);

        generateMap();
    }

    void generateMap() {
        while (!stack.empty()) {
            current = stack.top();
            Cell* next = checkNeighbours(current);

            if (next != nullptr) {
                next->visited = true;
                stack.push(next);
                removeWalls(current, next);
                current = next;
            }
            else {
                if (!stack.empty()) {
                    //current = stack.top();
                    stack.pop();
                }
            }
        }
    }

    Cell* checkNeighbours(Cell* cell) {
        std::vector<Cell*> neighbours;
        int top = getIndex(cell->col, cell->row - 1);
        int right = getIndex(cell->col + 1, cell->row);
        int bottom = getIndex(cell->col, cell->row + 1);
        int left = getIndex(cell->col - 1, cell->row);

        if (top != -1 && !grid[top].visited) neighbours.push_back(&grid[top]);
        if (right != -1 && !grid[right].visited) neighbours.push_back(&grid[right]);
        if (bottom != -1 && !grid[bottom].visited) neighbours.push_back(&grid[bottom]);
        if (left != -1 && !grid[left].visited) neighbours.push_back(&grid[left]);

        if (neighbours.empty()) return nullptr;

        // creating random number
        std::uniform_int_distribution<int> distribution(0, neighbours.size() - 1);
        int r = distribution(rng);

        return neighbours[r];
    }

    static void removeWalls(Cell* current, Cell* next) {
        int dx = current->col - next->col;
        int dy = current->row - next->row;

        if (dx == 1) {
            current->walls[3] = false;
            next->walls[1] = false;
        }
        if (dx == -1) {
            current->walls[1] = false;
            next->walls[3] = false;
        }
        if (dy == 1) {
            current->walls[0] = false;
            next->walls[2] = false;
        }
        if (dy == -1) {
            current->walls[2] = false;
            next->walls[0] = false;
        }
    }



    void draw_map(sf::RenderWindow& window) {
        auto cellSize = static_cast<float>(Config::CELL_SIZE);
        sf::Color wallColor = sf::Color::White;

        for (const auto& cell : grid) {
            float x = cell.col * cellSize;
            float y = cell.row * cellSize;

            if (cell.walls[0]) {
                sf::Vertex line[] = {
                    sf::Vertex{{x, y}, wallColor},
                    sf::Vertex{{x + cellSize, y}, wallColor},
                };
                window.draw(line, 2, sf::PrimitiveType::Lines);
            }
            if (cell.walls[1]) {
                sf::Vertex line[] = {
                    sf::Vertex{{x + cellSize, y}, wallColor},
                    sf::Vertex{{x + cellSize, y + cellSize}, wallColor},
                };
                window.draw(line, 2, sf::PrimitiveType::Lines);
            }
            if (cell.walls[2]) {
                sf::Vertex line[] = {
                    sf::Vertex{{x, y + cellSize}, wallColor},
                    sf::Vertex{{x + cellSize, y + cellSize}, wallColor},
                };
                window.draw(line, 2, sf::PrimitiveType::Lines);
            }
            if (cell.walls[3]) {
                sf::Vertex line[] = {
                    sf::Vertex{{x, y}, wallColor},
                    sf::Vertex{{x, y + cellSize}, wallColor},
                };
                window.draw(line, 2, sf::PrimitiveType::Lines);
            }
        }
    }

    void draw_minimap(sf::RenderWindow& window, float scale) {
        auto cellSize = static_cast<float>(Config::CELL_SIZE);

        sf::Color bgColor = sf::Color::Black;
        sf::Color wallColor = sf::Color::White;

        // --- BackGround Rectangle ---
        sf::RectangleShape bg;
        bg.setSize({Config::WIDTH * scale, Config::HEIGHT * scale});
        bg.setPosition({0, 0});
        bg.setFillColor(bgColor);
        window.draw(bg);

        // --- Minimap ---
        for (const auto& cell : grid) {
            float x = cell.col * cellSize;
            float y = cell.row * cellSize;

            if (cell.walls[0]) {
                sf::Vertex line[] = {
                    sf::Vertex{{x * scale, y * scale}, wallColor},
                    sf::Vertex{{(x + cellSize) * scale, y * scale}, wallColor},
                };
                window.draw(line, 2, sf::PrimitiveType::Lines);
            }
            if (cell.walls[1]) {
                sf::Vertex line[] = {
                    sf::Vertex{{(x + cellSize) * scale, y * scale}, wallColor},
                    sf::Vertex{{(x + cellSize) * scale, (y + cellSize) * scale}, wallColor},
                };
                window.draw(line, 2, sf::PrimitiveType::Lines);
            }
            if (cell.walls[2]) {
                sf::Vertex line[] = {
                    sf::Vertex{{x * scale, (y + cellSize) * scale}, wallColor},
                    sf::Vertex{{(x + cellSize) * scale, (y + cellSize) * scale}, wallColor},
                };
                window.draw(line, 2, sf::PrimitiveType::Lines);
            }
            if (cell.walls[3]) {
                sf::Vertex line[] = {
                    sf::Vertex{{x * scale, y * scale} , wallColor},
                    sf::Vertex{{x * scale, (y + cellSize) * scale}, wallColor},
                };
                window.draw(line, 2, sf::PrimitiveType::Lines);
            }
        }
    }

    int getCellIndex(float x, float y) {
        int col = x / Config::CELL_SIZE;
        int row = y / Config::CELL_SIZE;
        return getIndex(col, row);
    }

    Cell* getCell(int index) {
        return &grid[index];
    }

    bool isWall(float x1, float y1, float x2, float y2) {
        Cell* current = &grid[getIndex(x1, y1)];
        Cell* next = &grid[getIndex(x2, y2)];

        int dx = current->col - next->col;
        int dy = current->row - next->row;

        if (dx == 0 && dy == 0) return false;

        if (dx == 1) {
            if (!current->walls[3] && !next->walls[1]) return false;
        }
        if (dx == -1) {
            if (!current->walls[1] && !next->walls[3]) return false;
        }
        if (dy == 1) {
            if (!current->walls[0] && !next->walls[2]) return false;
        }
        if (dy == -1) {
            if (!current->walls[2] && !next->walls[0]) return false;
        }
        return true;
    }
};



bool isWallHorizontal(Cell* current, Cell* next) {
    int dx = current->col - next->col;

    if (dx == 0) return false;

    if (dx == 1) {
        if (!current->walls[3] && !next->walls[1]) return false;
    }
    if (dx == -1) {
        if (!current->walls[1] && !next->walls[3]) return false;
    }
    return true;
}

bool isWallVertical(Cell* current, Cell* next) {
    int dy = current->row - next->row;

    if (dy == 0) return false;

    if (dy == 1) {
        if (!current->walls[0] && !next->walls[2]) return false;
    }
    if (dy == -1) {
        if (!current->walls[2] && !next->walls[0]) return false;
    }
    return true;
}