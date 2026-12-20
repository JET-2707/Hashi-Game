#pragma once

#include "island.hpp"
#include <vector>

constexpr int MINIMUM_WIDTH = 6;
constexpr int MINIMUM_HEIGHT = 9;
constexpr int MAXIMUM_WIDTH = 15;
constexpr int MAXIMUM_HEIGHT = 22;

class Board {
private:
    std::vector<std::vector<int>> grid; // the cell at position (x,y) is accessed from "grid[y][x]"
    std::vector<Island> islands_list;
public:
    Board(int, int);

    // GETTERS
    int getWidth() const;
    int getHeight() const;
    int getNumIslands() const;

    int getCell(Coordinates) const;
    const Island& getIsland(int) const;
    Island& getIsland(int);

    // METHODS
    int addIsland(int, Coordinates); // add to the grid and returns the index o the list
    void calculateNeighbors(); // only when all the islands are on the grid
    void resetBridges();
    
    bool isInsideBoard(Coordinates) const;

    void showBoard() const; // only to test
};