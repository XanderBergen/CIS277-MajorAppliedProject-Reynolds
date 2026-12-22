#include "GameMap.h"

#include <iostream>
#include <string>

int main(int argc, char* argv[])
{
    if (argc > 2)
    {
        std::cerr << "Usage: pathfinder [map file]\n";
        return 1;
    }

    // Use the sample map unless a different file is specified.
    std::string filename = argc == 2 ? argv[1] : "maps/map1.txt";
    GameMap map;
    std::string error;

    if (!map.loadFromFile(filename, error))
    {
        std::cerr << "Error: " << error << '\n';
        return 1;
    }

    std::cout << "===== Video Game Pathfinder =====\n\n";
    std::cout << "Map: " << filename << '\n';
    std::cout << "Dimensions: " << map.getRows() << " rows x "
              << map.getCols() << " columns\n\n";
    map.display();
    std::cout << "\nLegend: # = Wall, . = Open space, S = Start, E = Destination\n";

    Position start = map.getStart();
    Position end = map.getEnd();
    std::cout << "Start (row, col): (" << start.row << ", " << start.col << ")\n";
    std::cout << "End (row, col): (" << end.row << ", " << end.col << ")\n";
    return 0;
}
