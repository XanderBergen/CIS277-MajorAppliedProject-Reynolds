# Major Applied Project: Github Showcase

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

## Tests and Results

## Demonstration

## Complexity, Tradeoffs, and Limitations

## AI Use and Reflection

## Sources and Credits
