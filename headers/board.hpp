#pragma once

#include "island.hpp"
#include <vector>

constexpr int MINIMUM_WIDTH = 6;
constexpr int MINIMUM_HEIGHT = 9;
constexpr int MAXIMUM_WIDTH = 15;
constexpr int MAXIMUM_HEIGHT = 22;

constexpr int NO_BRIDGE = -1;

enum class BridgesType { NO_ONE, SIMPLE, DOUBLE };

struct Bridge {
    int island_A, island_B; // index of the connected islands. The smaller is the first
    BridgesType type;
};

class Board {
private:
    std::vector<std::vector<int>> grid; // the cell at position (x,y) is accessed from "grid[y][x]"
    std::vector<Island> islands_list;
    std::vector<Bridge> bridges_list;

    bool indxInIslandList(int) const;

    int searchBridge(int, int) const; // return the index in the bridges list
    bool areNeighbors(int, int) const;
public:
    Board(int, int);

    // GETTERS
    int getWidth() const;
    int getHeight() const;

    const std::vector<Bridge>& getBridgesList() const;
    BridgesType getBridgeType(int, int) const;
    
    int getCell(Coordinates) const;
    int getNumIslands() const;
    const Island& getIsland(int) const;
    Island& getIsland(int);

    // METHODS
    int addIsland(int, Coordinates); // add to the grid and returns the index o the list
    void calculateNeighbors(); // only when all the islands are on the grid
    void resetBridges();
    bool isInsideBoard(Coordinates) const;

    void showBoard() const; // only to test

    // BRIDGES
    bool addBridge(int, int);
    bool removeBridge(int, int);
};