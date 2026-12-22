#include "GameMap.h"
#include "Pathfinding.h"

#include <iomanip>
#include <iostream>
#include <string>

std::string getMoveCount(const SearchResult& result)
{
    if (result.path.empty())
        return "N/A";
    return std::to_string(result.path.size() - 1);
}

// Display the map with only the final successful route marked.
void displaySearchResult(const GameMap& map, const std::string& name,
                         const SearchResult& result)
{
    std::cout << '\n' << name << '\n';
    map.displayPath(result.path, std::cout);
    if (result.path.empty())
        std::cout << "Destination is unreachable.\n";
    else
        std::cout << "Path found.\n";
}

// Compare both algorithms using the same measurements.
void displayComparison(const SearchResult& bfs, const SearchResult& dfs)
{
    std::cout << "\n===== Algorithm Comparison =====\n\n";
    std::cout << std::left << std::setw(24) << "Measurement"
              << std::setw(12) << "BFS" << "DFS\n";
    std::cout << std::setw(24) << "Path found"
              << std::setw(12) << (bfs.path.empty() ? "No" : "Yes")
              << (dfs.path.empty() ? "No" : "Yes") << '\n';
    std::cout << std::setw(24) << "Moves"
              << std::setw(12) << getMoveCount(bfs) << getMoveCount(dfs) << '\n';
    std::cout << std::setw(24) << "Positions explored"
              << std::setw(12) << bfs.explored << dfs.explored << '\n';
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
    std::cout << "Original Map\n";
    map.display();
    std::cout << "\nLegend: # = Wall, . = Open space, S = Start, E = Destination, * = Path\n";

    Position start = map.getStart();
    Position end = map.getEnd();
    std::cout << "Start (row, col): (" << start.row << ", " << start.col << ")\n";
    std::cout << "End (row, col): (" << end.row << ", " << end.col << ")\n";

    SearchResult bfs = breadthFirstSearch(map);
    SearchResult dfs = depthFirstSearch(map);
    displaySearchResult(map, "Breadth-First Search (BFS)", bfs);
    displaySearchResult(map, "Depth-First Search (DFS)", dfs);
    displayComparison(bfs, dfs);
    return 0;
}
