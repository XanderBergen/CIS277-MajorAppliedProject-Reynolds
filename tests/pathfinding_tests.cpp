#include "Pathfinding.h"

#include <cstdlib>
#include <iostream>
#include <stdexcept>
#include <string>

namespace
{
    void check(bool condition, const std::string& message)
    {
        if (!condition)
            throw std::runtime_error(message);
    }

    bool samePosition(Position first, Position second)
    {
        return first.row == second.row && first.col == second.col;
    }

    // Verify endpoints, movement, walkability, and absence of repeated tiles.
    void checkPath(const GameMap& map, const SearchResult& result)
    {
        check(!result.path.empty(), "Expected a path.");
        check(samePosition(result.path.front(), map.getStart()), "Incorrect start.");
        check(samePosition(result.path.back(), map.getEnd()), "Incorrect destination.");
        std::vector<std::vector<bool>> visited(map.getRows(),
            std::vector<bool>(map.getCols(), false));
        for (std::size_t i = 0; i < result.path.size(); ++i)
        {
            Position current = result.path[i];
            check(map.isWalkable(current), "Path crosses a wall or boundary.");
            check(!visited[current.row][current.col], "Path repeats a position.");
            visited[current.row][current.col] = true;
            if (i > 0)
            {
                Position previous = result.path[i - 1];
                check(std::abs(current.row - previous.row)
                    + std::abs(current.col - previous.col) == 1, "Invalid move.");
            }
        }
        check(result.explored >= result.path.size(), "Incorrect explored count.");
    }

    void checkExactPath(const SearchResult& result, const std::vector<Position>& expected)
    {
        check(result.path.size() == expected.size(), "Incorrect path size.");
        for (std::size_t i = 0; i < expected.size(); ++i)
            check(samePosition(result.path[i], expected[i]), "Unexpected route.");
    }

    void checkResult(const GameMap& map, const SearchResult& result,
                     int moves, std::size_t explored)
    {
        if (moves == -1)
            check(result.path.empty(), "Expected no path.");
        else
        {
            checkPath(map, result);
            check(result.path.size() == static_cast<std::size_t>(moves) + 1,
                  "Incorrect move count.");
        }
        check(result.explored == explored, "Incorrect explored count.");
    }

    void report(const std::string& name, const SearchResult& bfs, const SearchResult& dfs)
    {
        auto moves = [](const SearchResult& result)
        {
            return result.path.empty() ? std::string("none")
                : std::to_string(result.path.size() - 1);
        };
        std::cout << "PASS: " << name << " | BFS moves=" << moves(bfs)
                  << ", explored=" << bfs.explored << " | DFS moves=" << moves(dfs)
                  << ", explored=" << dfs.explored << '\n';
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
            check(loaded, "Could not load " + filename + ": " + error);
        };
        auto run = [&](const std::string& name, int bfsMoves, std::size_t bfsCount,
                       int dfsMoves, std::size_t dfsCount)
        {
            SearchResult bfs = breadthFirstSearch(map);
            SearchResult dfs = depthFirstSearch(map);
            checkResult(map, bfs, bfsMoves, bfsCount);
            checkResult(map, dfs, dfsMoves, dfsCount);
            report(name, bfs, dfs);
        };

        // Normal map. The Manhattan distance of 15 is attainable.
        load("maps/map1.txt");
        run("Sample map", 15, 54, 21, 22);

        // DFS takes the long way around the wall; BFS takes the short route.
        load("tests/maps/detour.txt");
        checkExactPath(breadthFirstSearch(map), {{0,0}, {1,0}, {2,0}});
        checkExactPath(depthFirstSearch(map),
            {{0,0}, {0,1}, {0,2}, {0,3}, {1,3}, {2,3}, {2,2}, {2,1}, {2,0}});
        run("Multiple routes", 2, 5, 8, 9);

        // DFS explores two dead-end tiles but neither belongs to its final route.
        load("tests/maps/dead_end.txt");
        checkExactPath(depthFirstSearch(map), {{0,0}, {1,0}, {2,0}, {2,1}, {2,2}});
        run("DFS backtracking", 4, 7, 4, 7);

        load("tests/maps/minimum.txt");
        run("Minimum map", 1, 2, 1, 2);

        load("tests/maps/unreachable.txt");
        run("Unreachable destination", -1, 2, -1, 2);

        load("tests/maps/changed.txt");
        run("Changed map", 3, 5, 3, 4);
        run("Repeated search", 3, 5, 3, 4);

        // Invalid input must not replace a previously valid map.
        check(!map.loadFromFile("tests/maps/invalid.txt", error) && !error.empty(),
              "Invalid map accepted.");
        run("Invalid input preserves previous map", 3, 5, 3, 4);

        GameMap emptyMap;
        SearchResult bfs = breadthFirstSearch(emptyMap);
        SearchResult dfs = depthFirstSearch(emptyMap);
        checkResult(emptyMap, bfs, -1, 0);
        checkResult(emptyMap, dfs, -1, 0);
        report("Unloaded map", bfs, dfs);
        std::cout << "All 9 pathfinding test scenarios passed.\n";
    }
    catch (const std::exception& error)
    {
        std::cerr << "FAIL: " << error.what() << '\n';
        return 1;
    }
    return 0;
}
