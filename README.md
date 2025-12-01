# Robot Behavior Tree Assignment

This project implements a Behavior Tree in C++ for a robot task: Navigate to a room, open the fridge, pick an apple, and exit.

## Prerequisites

- C++17 Compiler (GCC/Clang)
- CMake (3.14+)
- Internet connection (to fetch `BehaviorTree.CPP` library automatically)

## Build Instructions

1. Create a build directory:
   ```bash
   mkdir build
   cd build
   ```

2. Configure the project (this will download the library):
   ```bash
   cmake ..
   ```

3. Build the executable:
   ```bash
   make
   ```

## Run Instructions

1. Ensure `tree.xml` is in the same directory where you run the executable (or update the path in `main.cpp`). If you are in the `build` directory, copy the xml file there:
   ```bash
   cp ../tree.xml .
   ```

2. Run the robot behavior tree:
   ```bash
   ./robot_bt
   ```

## Expected Output

You should see a sequence of actions corresponding to the flow diagram:
1. Move to Room Door
2. Check if Room Door is closed (Simulated YES) -> Open Room Door
3. Enter Room
4. Move to Fridge Door
5. Check if Fridge Door is closed (Simulated YES) -> Open Fridge Door
6. Find Apple
7. Pick Apple
8. Close Fridge Door
9. Move to Room Door
10. Exit Room
