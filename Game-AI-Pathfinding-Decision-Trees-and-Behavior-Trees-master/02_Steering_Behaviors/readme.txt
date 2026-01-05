# Steering Behaviors - Implementation Guide

This module implements various steering behaviors for autonomous agents, including velocity matching, orientation matching, wander behavior, and flocking.

## Building and Running

Each task has its own folder and Makefile. To run any task:

```bash
cd <task_folder>
rm -rf main main.o
make
./main
```

## Module Structure

### Task 1: Velocity Matching
Implements velocity matching steering behavior for agents to synchronize their velocities.

### Task 2: Orientation and Position Matching
Implements orientation and position matching behaviors. 

**Configuration Options:**
- By default, parameters are set for the optimized method
- To use the early stage method, modify `OrientationMatching.cpp` (line 74-78):
  - `maxAngularAcceleration = 500.f`
  - `maxRotation = 200.f`
  - `timeToTarget = 0.00001f`
  - `targetRadius = 20.f`
- For the optimized method, use:
  - `maxAngularAcceleration = 325.f`
  - `maxRotation = 100.f`
  - `timeToTarget = 0.01f`
  - `targetRadius = 10.f`

### Task 3: Wander Behavior
Implements wander behavior for autonomous agent movement.

- **task3_crude/**: Initial implementation approach
- **task3_final/**: Optimized final implementation (recommended)

### Task 4: Flocking Behavior
Implements flocking behavior with multiple agents.

**Configuration:**
To change the number of boids, modify `main.cpp` (line 95):
```cpp
numberOfBoids = 10;  // Adjust this value
```

## Screenshots

Each task folder contains a `screenshots/` directory with visual results of the implementations.
