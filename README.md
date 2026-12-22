# Major Applied Project: Github Showcase - Video Game Pathfinding

## Student

- Name: Alexander Reynolds
- Course: CIS-277-B010.2026FA

## Project Overview and Chosen Pathway

For my Major Applied Project I chose Pathway B, to create an original program. I created a video game path finding program using C++23, with the intent of showing how different search algorithms can be used to navigate a virtual map. This program is made for game developers who want to test and compare different path finding methods on varied maps.
The program loads a 2D map from a text file, and uses Breadth-First Search (BFS) and Depth-First Search (DFS) to find a path between a starting position and a destination while avoiding obstacles. The original map and the paths found by both algorithms are displayed in the terminal. The program also compares whether a path was found, the number of moves required, and the number of positions explored by each algorithm.
This project applies several concepts learned in CIS 277, including graphs, queues, recursion, and search algorithms. All seven success criteria in my initial plan were satisfied, and the program was locally tested for accuracy, as well as memory and undefined behavior testing.

## Initial Plan and Success Criteria

### Initial Plan

I will be going with Pathway B, to create an original program. I will create a path finding program for a video game, with the intent of demonstrating how different search algorithms can be used to navigate a video game map. This program is intended for game developers to help visualize and compare different path finding algorithms.
I will represent the map using a 2D grid, with each position containing either an open space, an obstacle, a starting position, or a destination. The map will be treated as a graph, with each walkable position representing a vertex, with edges connecting adjacent walkable positions. Movement will be limited to 4 directions, up down left and right.
I will implement a Breadth-First Search (BFS) using a FIFO queue, similar to Assignment 5. When an un-visited position is discovered, it will be marked as visited, its parent recorded, and it will be added to the queue. Once the destination is reached, I will follow the recorded parents backwards to reconstruct the shortest path.
I will also implement Depth-First Search (DFS) using recursion. Each visited position will be marked before recursively searching its un-visited neighbors. If the destination is reached, the successful path will be reconstructed. This will allow the user to compare BFS and DFS.
The map will be loaded from a text file and displayed in the terminal using different characters to represent each type of tile. After each search, the program will display the resulting path, the number of moves required to reach the destination, and the number of positions explored. If the destination cannot be reached, the program will let the user know.
This project will use many concepts from CIS 277. Graphs will be used to represent the map as a collection of connected walkable positions. I will implement the search algorithms Depth-First Search and Breadth-First Search to find and reconstruct paths. I will use a FIFO queue to control the order in which positions are processed during BFS. I will use recursive function calls to explore positions during DFS.

### Success Criteria

1. The program correctly loads and displays a map from a text file.
2. BFS finds the shortest possible path between the starting position and destination whenever a valid path exists.
3. DFS finds a valid path between the starting position and destination whenever a valid path exists.
4. Neither algorithm generates a path that passes through obstacles or outside the boundaries of the map.
5. Both algorithms correctly identify when a destination is unreachable.
6. The program accurately displays the resulting paths, path lengths, and number of positions explored.
7. The program rejects invalid map inputs without crashing.

### Development Milestones

1. Implement map representation, file loading, and terminal display.
2. Implement BFS and DFS with path reconstruction.
3. Implement path visualization and algorithm comparison.
4. Conduct testing and correct any identified issues
5. Complete documentation, complexity analysis, and demonstration.

## Data Structures, Algorithms, and Design Decisions

### Map Representation and Graphs

The map is represented by using a vector of strings in GameMap.h and GameMap.cpp, with each string representing a row, and each character representing a tile. A Position structure is used to store the row and column of individual positions on the map.
The map is treated as a graph, with each walkable position representing a vertex, and edges connecting adjacent walkable positions. Instead of creating an adjacency list like in Assignment 5, the neighboring vertices are determined during the search by checking the 4 positions surrounding the current position. This allows the program to represent the graph without needing to separately store its edges. Both algorithms search neighboring positions in the same order: up, right, down, and left. This allows the results to be consistent and reproducible.
The isInBounds() and isWalkable() functions are used to prevent the algorithms from searching positions outside the map, or moving through obstacles.
A map is fully validated before replacing the previously loaded map. This prevents invalid inputs from modifying an existing valid map.

### Breadth-First Search

BFS is implemented in the breadthFirstSearch() function in Pathfinding.cpp. A FIFO queue is used to store positions that have been discovered but have not yet been processed. A 2D vector of booleans keeps track of visited positions, and a 2D vector of Position structures stores the parent of each discovered position. The program uses the C++ standard library for its vectors and FIFO queue, while the search algorithms and path reconstruction are implemented within the project.
When an unvisited, walkable position is discovered it is marked as visited, its parent is recorded, and it is added to the queue. Marking positions when they are added to the queue prevents the same position from being added multiple times.\
Once the destination is reached, the recorded parents are followed backwards until the starting position. The resulting vector is then reversed to put the path in the correct order. Because BFS processes positions in order of their distance from the starting position, it guarantees the shortest path when all movements have the same cost.

### Depth-First Search

DFS is implemented in the depthFirstSearch() and dfsVisit() functions in Pathfinding.cpp. Instead of using a queue, DFS uses recursive function calls to explore one route before searching another. Like BFS, it uses a 2D vector of booleans to keep track of visited positions. Each algorithm maintains its own vector of visited positions, preventing one search from interfering with another.
Each position is added to the path vector when it is visited. If none of its unvisited neighbors lead to the destination, the position is removed from the path, and the function returns to the previous recursive call. Positions remain marked as visited after backtracking to prevent them from being searched multiple times.
Unlike BFS, DFS does not guarantee the shortest path, as it follows one route at a time instead of processing positions in order of their distance from the starting position.

### Path Visualization and Algorithm Comparison

Both algorithms return a SearchResult structure, defined in Pathfinding.h. It contains a vector of positions representing the resulting path and a count of the number of positions explored.
The displayPath() function in GameMap.cpp creates a temporary copy of the original map and replaces the open spaces along the path with * characters. Creating the copy prevents the original map from being modified, allowing BFS and DFS to be displayed independently.
The displayComparison() function in main.cpp compares whether each algorithm found a path, the number of moves required to reach the destination, and the number of positions explored. The number of moves is calculated by subtracting 1 from the number of positions in the path, because the starting position does not count as a move.

## My Contribution

I completed this project individually. I came up with the idea for the program, determined the scope and wrote my initial plan for implementation. I created each of the source files in this project with the assistance of ChatGPT, analyzing all of the code generated to verify it worked as intended. I then compiled and ran each of the programs locally, confirming that they worked as expected, including memory and undefined behavior testing. The results of my tests during the first 4 development milestones are recorded under tests/results.

## Setup and Run Instructions

### Requirements

- C++23-compatible compiler (GCC)
- MSYS2 UCRT64 (Windows)
- MSYS2 CLANG64 (optional, for sanitizer testing)

The program uses the C++ standard library and does not require any additional libraries or dependencies.

### How to Compile

Open a terminal in the root directory of the repository.

Compile the main program:

```bash
g++ -std=c++23 -Wall -Wextra -pedantic main.cpp GameMap.cpp Pathfinding.cpp -o pathfinder.exe
```

Compile the test programs:

```bash
g++ -std=c++23 -Wall -Wextra -pedantic -I. tests/map_tests.cpp GameMap.cpp -o map_tests.exe
g++ -std=c++23 -Wall -Wextra -pedantic -I. tests/pathfinding_tests.cpp GameMap.cpp Pathfinding.cpp -o pathfinding_tests.exe
g++ -std=c++23 -Wall -Wextra -pedantic -I. tests/display_tests.cpp GameMap.cpp Pathfinding.cpp -o display_tests.exe
```

### How to Run

Run the main program using the default map (`maps/map1.txt`):

```bash
./pathfinder.exe
```

To use a different map, provide its file path as a command-line argument:

```bash
./pathfinder.exe tests/maps/detour.txt
```

Run the automated test programs:

```bash
./map_tests.exe
./pathfinding_tests.exe
./display_tests.exe
```

### Map Format

Maps are stored as text files using the following characters:

| Character | Description |
|---|---|
| `.` | Open space |
| `#` | Obstacle |
| `S` | Starting position |
| `E` | Destination |
| `*` | Path found by the algorithm (output only) |

All rows must have the same length, and each map must contain exactly one starting position and one destination. Custom maps can be created using any text editor.

Example map (`tests/maps/detour.txt`):

```text
S...
.##.
E...
```

The program will display the original map, the paths found by BFS and DFS, and a comparison of both algorithms. For this example, BFS finds a path requiring 2 moves, while DFS finds a path requiring 8 moves.

## Tests and Results

All programs were compiled and tested locally using GCC with C++23 in MSYS2 UCRT64. The main program was tested using each of the provided maps, as well as invalid inputs. The three automated test programs were also compiled and executed.
Tests were done during each of the first 4 milestone stages of the project. The results of these tests are documented under /tests/results.

### Pathfinding Test Results

The following table compares the expected and actual results for each map. All numerical results are listed in BFS/DFS order.

| Test Map | Expected Moves | Actual Moves | Expected Positions Explored | Actual Positions Explored | Result |
|---|---|---|---|---|---|---|
| `map1.txt` | 15/21 | 15/21 | 54/22 | 54/22 | PASS |
| `detour.txt` | 2/8 | 2/8 | 5/9 | 5/9 | PASS |
| `dead_end.txt` | 4/4 | 4/4 | 7/7 | 7/7 | PASS |
| `minimum.txt` | 1/1 | 1/1 | 2/2 | 2/2 | PASS |
| `unreachable.txt` | N/A | N/A | 2/2 | 2/2 | PASS |
| `changed.txt` | 3/3 | 3/3 | 5/4 | 5/4 | PASS |

### Additional Test Results

| Test | Expected Result | Actual Result | Status |
|---|---|---|---|
| Invalid map | Reject invalid characters | Invalid character error displayed | PASS |
| Nonexistent map | Reject missing file | Could not open map file error displayed | PASS |
| Too many arguments | Display usage instructions | Usage instructions displayed | PASS |
| Repeated searches | Identical search results | Results remained unchanged | PASS |
| Invalid map loaded after valid map | Preserve previous map | Previous map remained unchanged | PASS |
| Path visualization | Preserve original map, walls, and endpoints | All preserved | PASS |
| DFS backtracking | Exclude dead-end positions from final path | Dead-end positions excluded | PASS |

### Memory and Undefined Behavior Testing

All four programs were compiled using Clang with AddressSanitizer and UndefinedBehaviorSanitizer enabled in MSYS2 CLANG64. All three automated test programs passed again, and the main program produced the expected results using the sample map. No sanitizer errors were reported.

### Final Testing Summary

| Test Program | Results |
|---|---|
| Map Loading Tests | 14/14 passed |
| Pathfinding Tests | 9/9 passed |
| Display Tests | 9/9 passed |
| Full Program Tests | 9/9 passed |
| AddressSanitizer | No errors reported |
| UndefinedBehaviorSanitizer | No errors reported |

All 41 regular test scenarios passed, and all seven success criteria established in my initial plan were satisfied in testing.

### Issues Identified and Corrected

During development, I encountered an issue where the test programs could not locate the test map files. I investigated this by comparing the file paths referenced in the test programs with the directory structure of the project. I corrected the file locations and references and reran the test programs to verify that the issue was resolved. No additional issues were identified during final testing.

## Demonstration

I created a PowerPoint presentation demonstrating the core functionality of the program using 4 different maps. The presentation includes screenshots of actual program execution, comparisons between BFS and DFS, explanations of the results, and a summary of my contributions and verification of functionality.
The reproducible run transcript includes the compilation command, execution commands, and complete terminal outputs for all 4 example maps. 
The PowerPoint presentation can be found at /demonstration/demonstration.pptx
The reproducible run transcript can be found at /demonstration/demonstration_transcript.txt

## Complexity, Tradeoffs, and Limitations

### Time and Space Complexity 

The input size n represents the total number of positions on the map, calculated by multiplying the number of rows by the number of columns.
BFS has a time complexity of O(n) because each position is added to the queue and processed at most once, with a maximum of 4 neighboring positions checked. Initializing the visited and parent vectors and reconstructing the path also take O(n) time in the worst case. BFS has a space complexity of O(n) because of the visited vector, parent vector, FIFO queue, and resulting path vector.
DFS also has a time complexity of O(n) as each position is visited at most once, even when backtracking occurs. DFS has a space complexity of O(n) because of the visited vector, recursive call stack, and path vector. In the worst case, the depth of recursion could be equal to the number of positions on the map.
Loading and displaying the map also takes O(n) time. Creating a temporary copy of the map for the path visualization requires O(n) additional space.

### Tradeoffs

BFS guarantees the shortest path when all movements have the same cost, while DFS only guarantees finding a valid path when one exists. Depending on the layout of the map and the order in which positions are searched, either algorithm may explore more positions than the other. 
For example, when searching the default map, BFS found a path of 15 moves and explored 54 positions, while DFS found a path of 21 moves and explored 22 positions. This shows that exploring fewer positions does not necessarily result in a shorter path.
An alternative design would be to implement DFS iteratively using a stack instead of recursive function calls. This would maintain the same worst-case time and space complexity, while avoiding the risk of overflowing the recursive call stack. I chose to implement recursion because it provides a straightforward way to implement DFS and backtracking, while applying concepts learned in CIS 277.

### Limitations

1. Movement is limited to 4 directions, so no diagonal movement.
2. All movements have the same cost, so weighted terrain cannot be implemented.
3. DFS does not guarantee the shortest path.
4. Recursive DFS may cause stack overflow when searching extremely large maps.
5. Maps are static and cannot be modified during a search.
6. Visualization is limited to characters in the terminal instead of using a GUI.

## AI Use and Reflection

I used ChatGPT throughout the development of this project to assist with the generation of the files used in this project. ChatGPT helped assist with the creation of the map loading and validation functions, the BFS and DFS implementations, the path visualization functions, and the test programs. 
I accepted the implementations of BFS and DFS because they followed the approach I outlined in my initial plan, and applied concepts learned in CIS 277. When reviewing the code I realized that the test files were referencing the wrong file path for the test maps, which I corrected during development. 
I verified all of the generated code by compiling and running each program locally multiple times throughout the development process. The results from these runs are documented in tests/results. I also performed AddressSanitizer and UndefinedBehaviorSanitizer testing, with 0 errors reported.
Throughout this project I gained a better understanding of how graphs can be represented without an adjacency list. I also learned how BFS and DFS can be implemented in video game path finding, and how each algorithm produces different results. I still need to practice implementing more complex algorithms independently without using AI to generate the initial code.

## Sources and Credits
I referenced previous CIS 277 assignments for concepts and implementation approaches, including FIFO queues from Assignment 2, recursion from Assignment 4, and graphs, BFS, DFS, and path reconstruction from Assignment 5. No code was directly copied from any of these assignments
I used ChatGPT to assist with code generation, test creation, and verifying assignment completeness.
