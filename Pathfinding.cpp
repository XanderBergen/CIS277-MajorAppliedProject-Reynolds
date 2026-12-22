#include "Pathfinding.h"

#include <algorithm>
#include <queue>

namespace
{
    // Check neighboring positions in the same order for both algorithms.
    const Position directions[] = {
        {-1, 0}, {0, 1}, {1, 0}, {0, -1}
    };

    bool samePosition(Position first, Position second)
    {
        return first.row == second.row && first.col == second.col;
    }

    bool dfsVisit(const GameMap& map, Position current, Position end,
                  std::vector<std::vector<bool>>& visited, SearchResult& result)
    {
        visited[current.row][current.col] = true;
        ++result.explored;
        result.path.push_back(current);

        if (samePosition(current, end))
            return true;

        for (Position direction : directions)
        {
            Position next = {current.row + direction.row, current.col + direction.col};
            if (map.isWalkable(next) && !visited[next.row][next.col])
            {
                if (dfsVisit(map, next, end, visited, result))
                    return true;
            }
        }

        // Remove this position from the path if it leads to a dead end.
        // It stays visited so that it will not be searched again.
        result.path.pop_back();
        return false;
    }
}

SearchResult breadthFirstSearch(const GameMap& map)
{
    SearchResult result;
    Position start = map.getStart();
    Position end = map.getEnd();
    if (!map.isWalkable(start) || !map.isWalkable(end))
        return result;

    std::vector<std::vector<bool>> visited(map.getRows(),
        std::vector<bool>(map.getCols(), false));
    std::vector<std::vector<Position>> parent(map.getRows(),
        std::vector<Position>(map.getCols(), {-1, -1}));
    std::queue<Position> frontier;

    visited[start.row][start.col] = true;
    frontier.push(start);

    while (!frontier.empty())
    {
        Position current = frontier.front();
        frontier.pop();
        ++result.explored;

        if (samePosition(current, end))
        {
            // Follow parent positions backwards from the destination.
            Position position = end;
            while (!samePosition(position, start))
            {
                result.path.push_back(position);
                position = parent[position.row][position.col];
            }
            result.path.push_back(start);
            std::reverse(result.path.begin(), result.path.end());
            return result;
        }

        for (Position direction : directions)
        {
            Position next = {current.row + direction.row, current.col + direction.col};
            if (map.isWalkable(next) && !visited[next.row][next.col])
            {
                // Mark on discovery to avoid adding a position more than once.
                visited[next.row][next.col] = true;
                parent[next.row][next.col] = current;
                frontier.push(next);
            }
        }
    }

    // No remaining positions to search and the destination was not reached.
    return result;
}

SearchResult depthFirstSearch(const GameMap& map)
{
    SearchResult result;
    Position start = map.getStart();
    Position end = map.getEnd();
    if (!map.isWalkable(start) || !map.isWalkable(end))
        return result;

    std::vector<std::vector<bool>> visited(map.getRows(),
        std::vector<bool>(map.getCols(), false));
    dfsVisit(map, start, end, visited, result);
    return result;
}
