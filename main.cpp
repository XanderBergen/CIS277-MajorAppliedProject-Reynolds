#include "GameMap.h"
#include "Pathfinding.h"

#include <iostream>
#include <string>

// Display basic search results until map path visualization is added.
void displaySearchResult(const std::string& name, const SearchResult& result)
{
    std::cout << "\n" << name << "\n";
    if (result.path.empty())
        std::cout << "Destination is unreachable.\n";
    else
    {
        std::cout << "Path found.\n";
        std::cout << "Moves: " << result.path.size() - 1 << '\n';
        std::cout << "Path: ";
        for (std::size_t i = 0; i < result.path.size(); ++i)
        {
            if (i != 0)
                std::cout << " -> ";
            std::cout << '(' << result.path[i].row << ", " << result.path[i].col << ')';
        }
        std::cout << '\n';
    }
    std::cout << "Positions explored: " << result.explored << '\n';
}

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
    SearchResult bfs = breadthFirstSearch(map);
    SearchResult dfs = depthFirstSearch(map);
    displaySearchResult("Breadth-First Search (BFS)", bfs);
    displaySearchResult("Depth-First Search (DFS)", dfs);
    return 0;
}

