# Major Applied Project: Github Showcase

## Student

- Name: Alexander Reynolds
- Course: CIS-277-B010.2026FA

## Project Overview and Chosen Pathway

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

## My Contribution / Team Contributions

## Setup and Run Instructions

## Tests and Results

## Demonstration

## Complexity, Tradeoffs, and Limitations

## AI Use and Reflection

## Sources and Credits
