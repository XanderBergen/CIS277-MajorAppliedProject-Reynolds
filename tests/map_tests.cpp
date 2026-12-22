#include "GameMap.h"

#include <filesystem>
#include <fstream>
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

    // The temporary directory is removed when the tests finish.
    struct TestFiles
    {
        std::filesystem::path directory;
        TestFiles()
        {
            const auto base = std::filesystem::temp_directory_path();
            for (int i = 0; i < 1000; ++i)
            {
                auto candidate = base / ("cis277_map_tests_" + std::to_string(i));
                if (std::filesystem::create_directory(candidate))
                {
                    directory = candidate;
                    return;
                }
            }
            throw std::runtime_error("Could not create test directory.");
        }
        ~TestFiles()
        {
            std::error_code error;
            std::filesystem::remove_all(directory, error);
        }
        std::string write(const std::string& name, const std::string& contents) const
        {
            auto path = directory / name;
            std::ofstream file(path, std::ios::binary);
            file << contents;
            file.close();
            check(static_cast<bool>(file), "Could not write test file.");
            return path.string();
        }
    };
}

int main()
{
    try
    {
        TestFiles files;
        GameMap map;
        std::string error;
        auto load = [&](const std::string& name, const std::string& contents)
        {
            return map.loadFromFile(files.write(name, contents), error);
        };
        auto reject = [&](const std::string& name, const std::string& contents)
        {
            check(!load(name, contents) && !error.empty(), name + " should be rejected.");
            std::cout << "PASS: " << name << " rejected: " << error << '\n';
        };

        check(load("normal.txt", "S.#\n..E\n"), "Normal map failed to load.");
        check(map.getRows() == 2 && map.getCols() == 3, "Incorrect dimensions.");
        check(map.getStart().row == 0 && map.getStart().col == 0, "Incorrect start.");
        check(map.getEnd().row == 1 && map.getEnd().col == 2, "Incorrect end.");
        check(map.isWalkable({0, 0}) && map.isWalkable({1, 2})
            && map.isWalkable({1, 0}) && !map.isWalkable({0, 2}), "Incorrect walkability.");
        check(!map.isInBounds({-1, 0}) && !map.isInBounds({0, -1})
            && !map.isInBounds({2, 0}) && !map.isInBounds({0, 3})
            && !map.isWalkable({-1, 0}), "Incorrect bounds check.");
        std::cout << "PASS: Normal map, positions, dimensions, walkability, and boundaries.\n";

        check(load("small.txt", "SE"), "Minimum map without final newline failed.");
        check(map.getRows() == 1 && map.getCols() == 2, "Incorrect minimum dimensions.");
        std::cout << "PASS: Minimum map without a final newline.\n";

        reject("empty.txt", "");
        reject("blank_row.txt", "S.\n\n.E\n");
        reject("uneven.txt", "S..\n.E\n");
        reject("invalid_tile.txt", "S?E\n");
        reject("missing_start.txt", ".E\n");
        reject("missing_end.txt", "S.\n");
        reject("duplicate_start.txt", "SSE\n");
        reject("duplicate_end.txt", "SEE\n");
        check(!map.loadFromFile((files.directory / "missing.txt").string(), error)
            && !error.empty(), "Missing file should be rejected.");
        std::cout << "PASS: Missing file rejected.\n";
        check(map.getRows() == 1 && map.getCols() == 2 && map.getEnd().col == 1,
            "Failed load changed the previous map.");
        std::cout << "PASS: Invalid loads preserve the previous valid map.\n";

        check(load("windows.txt", "S#\r\n.E\r\n"), "CRLF map failed to load.");
        check(map.getRows() == 2 && map.getCols() == 2, "Incorrect CRLF dimensions.");
        std::cout << "PASS: Windows line endings and changed input.\n";
        check(load("blocked.txt", "S#E\n"), "Unreachable map should still load.");
        check(!map.isWalkable({0, 1}), "Wall should not be walkable.");
        std::cout << "PASS: Valid map with an unreachable destination loads.\n";
        std::cout << "All map-loading tests passed.\n";
    }
    catch (const std::exception& error)
    {
        std::cerr << "FAIL: " << error.what() << '\n';
        return 1;
    }
    return 0;
}
