#pragma once

#include <iosfwd>
#include <string>
#include <vector>

struct Position
{
    int row;
    int col;
};

class GameMap
{
public:
    bool loadFromFile(const std::string& filename, std::string& error);
    void display() const;
    void displayPath(const std::vector<Position>& path, std::ostream& output) const;

    int getRows() const;
    int getCols() const;
    Position getStart() const;
    Position getEnd() const;
    bool isInBounds(Position position) const;
    bool isWalkable(Position position) const;

private:
    std::vector<std::string> grid;
    Position start = { -1, -1 };
    Position end = { -1, -1 };
};
