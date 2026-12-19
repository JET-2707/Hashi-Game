#include "../headers/island.hpp"
#include <array>
#include <cassert>

Island::Island(int bridges, Coordinates pos)
     : required_bridges(bridges), current_bridges(0), position(pos) { 
        assert(bridges>=1 && bridges<=8 && "ISLAND: required_bridges out of range (1-8)");
        neighbors.fill(NO_ISLAND); 
}

int Island::getRequiredBridges() const { return required_bridges; }
int Island::getCurrentBridges() const { return current_bridges; }
Coordinates Island::getPosition() const { return position; }

std::array<int, 4> Island::getNeighbors() const { return neighbors; }
int Island::getNeighbor(NeighborsDirections direction) const { return neighbors[direction]; }

void Island::addBridge(){ current_bridges++; }
void Island::removeBridge(int bridges){
    assert((bridges == 1 || bridges == 2) && "REMOVE_BRIDGE: bridges out of range (1-2)");
    assert(current_bridges - bridges >= 0 && "REMOVE_BRIDGE: can't remove more bridges from the current_bridges");
    current_bridges -= bridges;
}
void Island::resetBridges() { current_bridges = 0; }

IslandState Island::getState() const {
    int missing_bridges = missingBridges();

    if (missing_bridges == 0) return IslandState::COMPLETE;
    if (missing_bridges < 0) return IslandState::EXCEEDED;
    return IslandState::INCOMPLETE;
}
int Island::missingBridges() const { return required_bridges - current_bridges; }

void Island::assignNeighbor(NeighborsDirections direction, int address){ neighbors[direction] = address; }
bool Island::hasNeighbor(NeighborsDirections direction) const { return (neighbors[direction] != NO_ISLAND); }

NeighborsDirections oppositeDirection(NeighborsDirections direction){
    switch (direction){
        case UP_ISLAND: return DOWN_ISLAND;
        case DOWN_ISLAND: return UP_ISLAND;
        case LEFT_ISLAND: return RIGHT_ISLAND;
        case RIGHT_ISLAND: return LEFT_ISLAND;
    } // switch
    assert(false);
}


#include <iostream>

void Island::showIsland() const {
    std::cout << "ISLAND" << std::endl
              << "| Required bridges (1-8): " << required_bridges << std::endl
              << "| Current bridges: " << current_bridges << std::endl
              << "| Position: (" << position.x << ", " << position.y << ")" << std::endl
              << "| Neighbors (address on the list)" << std::endl
              << "| | UP: "; 
    if (neighbors[UP_ISLAND] == NO_ISLAND) std::cout << "No neighbor" << std::endl;
    else std::cout << neighbors[UP_ISLAND] << std::endl;
    std::cout << "| | DOWN: ";
    if (neighbors[DOWN_ISLAND] == NO_ISLAND) std::cout << "No neighbor" << std::endl;
    else std::cout << neighbors[DOWN_ISLAND] << std::endl;
    std::cout << "| | LEFT: ";
    if (neighbors[LEFT_ISLAND] == NO_ISLAND) std::cout << "No neighbor" << std::endl;
    else std::cout << neighbors[LEFT_ISLAND] << std::endl;
    std::cout << "| | RIGHT: ";
    if (neighbors[RIGHT_ISLAND] == NO_ISLAND) std::cout << "No neighbor" << std::endl;
    else std::cout << neighbors[RIGHT_ISLAND] << std::endl;
}