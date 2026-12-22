#include "GameMap.h"
#include "Pathfinding.h"

#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>

namespace
{
    void check(bool condition, const std::string& message)
    {
        if (!condition)
            throw std::runtime_error(message);
    }

    std::string render(const GameMap& map, const std::vector<Position>& path)
    {
        std::ostringstream output;
        map.displayPath(path, output);
        return output.str();
    }

    void checkDisplay(const std::string& name, const std::string& actual,
        const std::string& expected)
    {
        std::cout << "Case: " << name << "\nExpected:\n" << expected
            << "Actual:\n" << actual;
        check(actual == expected, name + ": map output does not match.");
        std::cout << "PASS: " << name << "\n\n";
    }
}

int main()
{
    try
    {
        GameMap map;
        std::string error;
        auto load = [&](const std::string& filename)
            {
                bool loaded = map.loadFromFile(filename, error);
                check(loaded, error);
            };

        load("tests/maps/detour.txt");
        const std::string original = "S...\n.##.\nE...\n";
        SearchResult bfs = breadthFirstSearch(map);
        SearchResult dfs = depthFirstSearch(map);
        checkDisplay("BFS shortest path", render(map, bfs.path), "S...\n*##.\nE...\n");
        checkDisplay("DFS longer path", render(map, dfs.path), "S***\n.##*\nE***\n");
        checkDisplay("Original preserved after both overlays", render(map, {}), original);
        checkDisplay("Repeated BFS overlay", render(map, breadthFirstSearch(map).path),
            "S...\n*##.\nE...\n");
        checkDisplay("Ignore walls and out-of-bounds positions; preserve endpoints",
            render(map, { { -1,0 },{ 0,4 },{ 1,1 },{ 0,0 },{ 2,0 } }), original);

        load("tests/maps/dead_end.txt");
        checkDisplay("DFS excludes backtracked positions", render(map, depthFirstSearch(map).path),
            "S..#\n*###\n**E#\n");
        load("tests/maps/minimum.txt");
        checkDisplay("Adjacent endpoints", render(map, breadthFirstSearch(map).path), "SE\n");
        load("tests/maps/unreachable.txt");
        const std::string unreachable = render(map, {});
        checkDisplay("Unreachable BFS", render(map, breadthFirstSearch(map).path), unreachable);
        checkDisplay("Unreachable DFS", render(map, depthFirstSearch(map).path), unreachable);
        std::cout << "All 9 display test scenarios passed.\n";
    }
    catch (const std::exception& error)
    {
        std::cerr << "FAIL: " << error.what() << '\n';
        return 1;
    }
    return 0;
}
