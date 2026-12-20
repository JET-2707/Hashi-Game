#include "../headers/board.hpp"
#include <vector>
#include <cassert>
#include <algorithm>

Board::Board(int width, int height){
    assert(width > 0 && height > 0 && "BOARD: dimensions must be positive");
    grid.assign(height, std::vector<int>(width, NO_ISLAND));
}

bool Board::indxInIslandList(int indx) const {
    return (indx >= 0 && indx < static_cast<int>(islands_list.size()));
}

int Board::getWidth() const { return grid[0].size(); }
int Board::getHeight() const { return grid.size(); }

const std::vector<Bridge>& Board::getBridgesList() const { return bridges_list; }

BridgesType Board::getBridgeType(int indx_A, int indx_B) const {
    assert(indxInIslandList(indx_A) && indxInIslandList(indx_B) && "GET BRIDGE TYPE: indx out of the list of islands' bounds");

    int bridge_indx = searchBridge(indx_A, indx_B);
    if (bridge_indx == NO_BRIDGE) return BridgesType::NO_ONE;

    return bridges_list[bridge_indx].type;
}

int Board::getCell(Coordinates position) const { 
    assert(isInsideBoard(position) && "GET CELL: position out of grid");
    return grid[position.y][position.x]; 
}
int Board::getNumIslands() const { return islands_list.size(); }

const Island& Board::getIsland(int indx) const {
    assert(indxInIslandList(indx) && "GET ISLAND: indx out of the list of islands' bounds");
    return islands_list[indx]; 
}
Island& Board::getIsland(int indx) { 
    assert(indxInIslandList(indx) && "GET ISLAND: indx out of the list of islands' bounds");
    return islands_list[indx]; 
}

int Board::addIsland(int bridges, Coordinates position){
    assert(isInsideBoard(position) && "ADD ISLAND: position out of grid");
    assert(getCell(position) == NO_ISLAND && "ADD ISLAND: position occupied for other island");

    Island island(bridges, position);
    int num_island = islands_list.size();
    
    islands_list.push_back(island);

    grid[position.y][position.x] = num_island;
    return num_island;
}

void Board::calculateNeighbors(){
    for (int y=0; y<getHeight(); y++){
        for (int x=0; x<getWidth(); x++){
            if (grid[y][x] != NO_ISLAND){
                int island = grid[y][x],
                    i=y-1;

                // UP NEIGHBOR
                while (i>=0){
                    if (grid[i][x] != NO_ISLAND){
                        islands_list[island].assignNeighbor(NeighborsDirections::UP_ISLAND, grid[i][x]);
                        break;
                    } // if
                    i--;
                } // while

                // DOWN NEIGHBOR
                i=y+1;
                while (i<getHeight()){
                    if (grid[i][x] != NO_ISLAND){
                        islands_list[island].assignNeighbor(NeighborsDirections::DOWN_ISLAND, grid[i][x]);
                        break;
                    } // if
                    i++;
                } // while

                // LEFT NEIGHBOR
                i=x-1;
                while (i>=0){
                    if (grid[y][i] != NO_ISLAND){
                        islands_list[island].assignNeighbor(NeighborsDirections::LEFT_ISLAND, grid[y][i]);
                        break;
                    } // if
                    i--;
                } // while

                // RIGHT NEIGHBOR
                i=x+1;
                while (i<getWidth()){
                    if (grid[y][i] != NO_ISLAND){
                        islands_list[island].assignNeighbor(NeighborsDirections::RIGHT_ISLAND, grid[y][i]);
                        break;
                    } // if
                    i++;
                } // while
            } // if
        } // for
    } // for
}

void Board::resetBridges(){    
    bridges_list.clear();
    for (Island& i : islands_list)
        i.resetBridges();
}

bool Board::isInsideBoard(Coordinates position) const {
    return (position.x >= 0 && position.x < getWidth() && position.y >= 0 && position.y < getHeight());
}

int Board::searchBridge(int indx_A, int indx_B) const {
    assert(indxInIslandList(indx_A) && indxInIslandList(indx_B) && "SEARCH BRIDGE: indx out of the list of islands' bounds");

    if (indx_A > indx_B) std::swap(indx_A, indx_B);

    for (int i=0; i<static_cast<int>(bridges_list.size()); i++) 
        if (bridges_list[i].island_A == indx_A && bridges_list[i].island_B == indx_B)
            return i;

    return NO_BRIDGE;
}

bool Board::areNeighbors(int indx_A, int indx_B) const {
    if (indx_A == indx_B) return false;
    std::array<int, 4> neighbors = islands_list[indx_A].getNeighbors();

    return (std::find(neighbors.begin(), neighbors.end(), indx_B) != neighbors.end());
}

bool Board::addBridge(int indx_A, int indx_B){
    assert(indxInIslandList(indx_A) && indxInIslandList(indx_B) && "ADD BRIDGE: indx out of the list of islands' bounds");
    if (!areNeighbors(indx_A, indx_B)) return false;

    if (indx_A > indx_B) std::swap(indx_A, indx_B);

    switch(getBridgeType(indx_A, indx_B)){
        case BridgesType::NO_ONE: {
            Bridge bridge {indx_A, indx_B, BridgesType::SIMPLE};
            bridges_list.push_back(bridge);

            islands_list[indx_A].addBridge();
            islands_list[indx_B].addBridge();
            return true;
        }
        case BridgesType::SIMPLE: {
            bridges_list[searchBridge(indx_A, indx_B)].type = BridgesType::DOUBLE;
            
            islands_list[indx_A].addBridge();
            islands_list[indx_B].addBridge();
            return true;
        }
        case BridgesType::DOUBLE: {
            return false; // if it's a DOUBLE bridge it does nothing
        }
    } // switch
    return false;
}

bool Board::removeBridge(int indx_A, int indx_B){
    assert(indxInIslandList(indx_A) && indxInIslandList(indx_B) && "REMOVE BRIDGE: indx out of the list of islands' bounds");

    BridgesType bridge_type = getBridgeType(indx_A, indx_B);
    if (bridge_type == BridgesType::NO_ONE) return false;

    bridges_list.erase(bridges_list.begin() + searchBridge(indx_A, indx_B));
    islands_list[indx_A].removeBridge(static_cast<int>(bridge_type));
    islands_list[indx_B].removeBridge(static_cast<int>(bridge_type));
    return true;
}

#include <iostream>
#include <iomanip>

void Board::showBoard() const {
    std::cout << "BOARD " << getWidth() << "x" << getHeight() << std::endl;

    // column numbers
    std::cout << "    ";
    for (int x = 0; x < getWidth(); x++)
        std::cout << std::setw(2) << x << " ";
    std::cout << std::endl;

    for (int y = 0; y < getHeight(); y++) {
        std::cout << std::setw(2) << y << "  "; // row number
        for (int x = 0; x < getWidth(); x++) {
            int cell = grid[y][x];
            if (cell == NO_ISLAND) std::cout << " . ";
            else std::cout << std::setw(2) << islands_list[cell].getRequiredBridges() << " ";
        }
        std::cout << std::endl;
    }
    std::cout << std::endl;
}