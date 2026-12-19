#pragma once

#include <array>

constexpr int NO_ISLAND = -1;

enum NeighborsDirections { UP_ISLAND, DOWN_ISLAND, LEFT_ISLAND, RIGHT_ISLAND };
enum class IslandState { COMPLETE, EXCEEDED, INCOMPLETE };

struct Coordinates { int x, y; };

class Island {
private:
    int required_bridges; // 1-8 bridges
    int current_bridges; // number of the bridges conected to this island
    Coordinates position;
    std::array<int, 4> neighbors; // contains the neighbor's address in the list of islands
public:
    Island(int, Coordinates);
    
    // GETTERS
    int getRequiredBridges() const;
    int getCurrentBridges() const;
    Coordinates getPosition() const;

    std::array<int, 4> getNeighbors() const;
    int getNeighbor(NeighborsDirections) const;

    // METHODS
    void addBridge();
    void removeBridge(int);
    void resetBridges();
    
    IslandState getState() const;
    int missingBridges() const;

    void assignNeighbor(NeighborsDirections, int);
    bool hasNeighbor(NeighborsDirections) const;

    void showIsland() const; // only to test
};

NeighborsDirections oppositeDirection(NeighborsDirections);