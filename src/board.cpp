#include "../headers/board.hpp"
#include <vector>
#include <cassert>

Board::Board(int width, int height){
    assert(width > 0 && height > 0 && "BOARD: dimensions must be positive");
    grid.assign(height, std::vector<int>(width, NO_ISLAND));
}

int Board::getWidth() const { return grid[0].size(); }
int Board::getHeight() const { return grid.size(); }
int Board::getNumIslands() const { return islands_list.size(); }

int Board::getCell(Coordinates position) const { 
    assert(isInsideBoard(position) && "GET CELL: position out of grid");
    return grid[position.y][position.x]; 
}
const Island& Board::getIsland(int indx) const {
    assert(indx >= 0 && indx < islands_list.size() && "GET ISLAND: indx out of the list of islands' bounds");
    return islands_list[indx]; 
}
Island& Board::getIsland(int indx) { return islands_list[indx]; }

int Board::addIsland(int bridges, Coordinates position){
    assert(isInsideBoard(position) && "ADD ISLAND: position out of grid");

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
    for (Island& i : islands_list)
        i.resetBridges();
}

bool Board::isInsideBoard(Coordinates position) const {
    return (position.x >= 0 && position.x < getWidth() && position.y >= 0 && position.y < getHeight());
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

int main(){
    Board b(5, 4);

    b.showBoard();
    std::cout << "Width: " << b.getWidth() << std::endl
              << "Height: " << b.getHeight() << std::endl
              << std::endl;
    
    b.addIsland(1, {0,0}); // A
    b.addIsland(2, {4,0}); // B
    b.addIsland(3, {0,3}); // C

    b.calculateNeighbors();
    
    b.showBoard();
    std::cout << "Width: " << b.getWidth() << std::endl
              << "Height: " << b.getHeight() << std::endl
              << std::endl;

    for (int i=0; i<b.getNumIslands(); i++)
        b.getIsland(i).showIsland();

    return 0;
}