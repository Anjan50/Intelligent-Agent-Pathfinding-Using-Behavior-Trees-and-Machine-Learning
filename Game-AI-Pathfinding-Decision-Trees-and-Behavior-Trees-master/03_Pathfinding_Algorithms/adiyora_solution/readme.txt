# Pathfinding Algorithms - Implementation Guide

This module implements high-performance pathfinding algorithms including Dijkstra's algorithm and A* search with various heuristics.

## Prerequisites

Install required dependencies:
```bash
sudo apt-get update
sudo apt-get install libboost-all-dev
```

## Building and Running

Each task can be built and run independently:

```bash
cd <task_folder>
make
./main
```

## Module Structure

### Task2-small: Small Graph Pathfinding
- Implements Dijkstra's algorithm
- Implements A* search algorithm
- Tested on small graph structures

### Task2-large: Large Graph Pathfinding
- Implements Dijkstra's algorithm
- Implements A* search algorithm
- Optimized for large, dense graphs (up to 10,000 nodes and 100 million edges)

### Task3: Heuristic Analysis
- A* with admissible heuristics
- A* with inadmissible heuristics
- Performance comparison and analysis

### Task4: SFML Visualization
- Interactive pathfinding visualization using SFML
- Real-time path computation and rendering
- Visual representation of algorithm execution

## Screenshots

Each folder contains a `screenshots/` directory with visual outputs demonstrating the pathfinding algorithms in action.
