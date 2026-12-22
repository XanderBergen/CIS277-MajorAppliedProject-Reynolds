#pragma once

#include "GameMap.h"

#include <cstddef>
#include <vector>

struct SearchResult
{
    std::vector<Position> path;
    std::size_t explored = 0;
};

SearchResult breadthFirstSearch(const GameMap& map);
SearchResult depthFirstSearch(const GameMap& map);
