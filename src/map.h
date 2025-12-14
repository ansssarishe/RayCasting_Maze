#pragma once

#include <vector>
#include <stack>
#include <random>
#include <chrono>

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

    Cell* current = nullptr;

    static int getIndex(int i, int j) {
        if (i < 0 || i > Config::COLUMNS - 1) return -1;
        if (j < 0 || j > Config::ROWS - 1) return -1;

        return j * Config::COLUMNS + i;
    }

public:
    Map() {
        grid.reserve(Config::ROWS * Config::COLUMNS);

        // filling the map with squares for now
        for (int i = 0; i < Config::COLUMNS; i++) {
            for (int j = 0; j < Config::ROWS; j++) {
                grid.push_back({i, j});
            }
        }

        current = &grid[0];
        current->visited = true;
        stack.push(current);
    }

    void generateMap() {
        while (!stack.empty()) {
            Cell* next = checkNeighbours(current);

            if (next != nullptr) {
                next->visited = true;
                stack.push(current);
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
        unsigned seed = std::chrono::high_resolution_clock::now().time_since_epoch().count();
        std::mt19937 generator(seed);
        std::uniform_int_distribution<int> distribution(1, 4);
        int r = distribution(seed);

        return &grid[r];
    }

    void removeWalls(Cell* current, Cell* next) {

    }
};