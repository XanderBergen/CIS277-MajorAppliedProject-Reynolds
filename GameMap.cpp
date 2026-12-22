#include "GameMap.h"

#include <fstream>
#include <iostream>
#include <limits>
#include <utility>

bool GameMap::loadFromFile(const std::string& filename, std::string& error)
{
    error.clear();
    std::ifstream file(filename);
    if (!file)
    {
        error = "Could not open map file: " + filename;
        return false;
    }

    // Validate the entire new map before replacing the current map.
    std::vector<std::string> newGrid;
    Position newStart = { -1, -1 };
    Position newEnd = { -1, -1 };
    std::string line;
    const auto maxDimension = static_cast<std::size_t>(std::numeric_limits<int>::max());

    while (std::getline(file, line))
    {
        // Support Windows line endings when running on Linux or macOS.
        if (!line.empty() && line.back() == '\r')
            line.pop_back();

        if (line.empty())
        {
            error = "Map contains an empty row.";
            return false;
        }
        if (line.size() > maxDimension || newGrid.size() >= maxDimension)
        {
            error = "Map dimensions are too large.";
            return false;
        }
        if (!newGrid.empty() && line.size() != newGrid.front().size())
        {
            error = "All map rows must have the same length.";
            return false;
        }

        int row = static_cast<int>(newGrid.size());
        for (int col = 0; col < static_cast<int>(line.size()); ++col)
        {
            char tile = line[col];
            if (tile == 'S')
            {
                if (newStart.row != -1)
                {
                    error = "Map contains more than one starting position.";
                    return false;
                }
                newStart = { row, col };
            }
            else if (tile == 'E')
            {
                if (newEnd.row != -1)
                {
                    error = "Map contains more than one destination.";
                    return false;
                }
                newEnd = { row, col };
            }
            else if (tile != '.' && tile != '#')
            {
                error = "Map contains an invalid character.";
                return false;
            }
        }
        newGrid.push_back(line);
    }

    if (file.bad() || !file.eof())
    {
        error = "Error while reading the map file.";
        return false;
    }
    if (newGrid.empty())
    {
        error = "Map file is empty.";
        return false;
    }
    if (newStart.row == -1 || newEnd.row == -1)
    {
        error = "Map must contain one starting position (S) and one destination (E).";
        return false;
    }

    grid = std::move(newGrid);
    start = newStart;
    end = newEnd;
    return true;
}

void GameMap::display() const
{
    for (const std::string& row : grid)
        std::cout << row << '\n';
}

// Mark the path on a copy so the original map stays unchanged.
void GameMap::displayPath(const std::vector<Position>& path, std::ostream& output) const
{
    std::vector<std::string> displayGrid = grid;
    for (Position position : path)
    {
        if (isInBounds(position) && displayGrid[position.row][position.col] == '.')
            displayGrid[position.row][position.col] = '*';
    }

    for (const std::string& row : displayGrid)
        output << row << '\n';
}

int GameMap::getRows() const
{
    return static_cast<int>(grid.size());
}

int GameMap::getCols() const
{
    if (grid.empty())
        return 0;
    return static_cast<int>(grid.front().size());
}

Position GameMap::getStart() const
{
    return start;
}

Position GameMap::getEnd() const
{
    return end;
}

bool GameMap::isInBounds(Position position) const
{
    return position.row >= 0 && position.row < getRows()
        && position.col >= 0 && position.col < getCols();
}

bool GameMap::isWalkable(Position position) const
{
    return isInBounds(position) && grid[position.row][position.col] != '#';
}
