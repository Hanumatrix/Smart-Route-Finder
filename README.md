# Smart Route Finder

A modular C++17 console application for finding and comparing routes in a network of Indian cities. The road distances are illustrative sample values, not live or actual navigation data.

## Overview

Smart Route Finder represents cities and roads as a weighted, bidirectional graph. It uses Dijkstra's algorithm for minimum-distance routes, BFS for minimum-hop routes, and Yen's algorithm for distinct simple alternative routes.

## Problem Statement

Given a source city and destination city, the application determines:

- the shortest route by total sample distance;
- routes with the fewest road segments;
- up to K distinct shortest simple alternative routes;
- whether two cities are connected;
- the direct roads from a selected city.

## Features

- List all available cities
- Display every bidirectional road
- Find a shortest route with Dijkstra
- Find up to K alternative routes with Yen
- Find a minimum-hop route with BFS
- Check connectivity between cities
- Display direct connections
- Gracefully reject invalid IDs and unreachable destinations
- Load and validate a separate sample dataset

## Technology Stack

- C++
- STL containers and algorithms
- CMake
- CTest
- GCC/MinGW
- Custom lightweight C++ test executables

## Project Architecture

```text
Smart-Route-Finder/
├── include/          Public class declarations
├── src/              Class implementations and entry point
├── data/             City and road dataset
├── tests/            Custom algorithm tests
├── CMakeLists.txt    Build and test configuration
├── README.md
├── INTERVIEW_PREPARATION.md
└── LICENSE
```

```mermaid
flowchart LR
    A[main.cpp] --> B[Application]
    B --> C[Graph]
    B --> D[RouteFinder]
    D --> C
    C --> E[City]
    C --> F[Edge]
    D --> G[Route]
    B --> H[data/cities.txt]
```

## Class Responsibilities

- `City`: Stores an immutable city ID and name.
- `Edge`: Stores a destination ID and non-negative finite road distance.
- `Graph`: Encapsulates cities and bidirectional adjacency lists.
- `Route`: Stores a city-ID path and its total distance.
- `RouteFinder`: Implements Dijkstra, BFS, Yen, reconstruction, and path validation.
- `Application`: Handles loading, input, menu control, and console output.

## Graph Representation

The graph uses `std::vector<std::vector<Edge>>` as an adjacency list. City names map to IDs using `std::unordered_map`. An adjacency list is appropriate because the network is sparse and efficient neighbor iteration is needed for graph searches.

For a bidirectional road between cities A and B, both adjacency lists contain the corresponding edge.

## Algorithms

### Dijkstra

Dijkstra initializes distances to infinity, sets the source to zero, and relaxes edges using a minimum-priority queue.

- Time: `O((V + E) log V)`
- Space: `O(V)`
- Use: minimum total road distance

A priority queue extracts the smallest known-distance vertex efficiently and allows Dijkstra to avoid repeated linear searches.

### BFS

BFS processes vertices in discovery order using `std::queue` and parent tracking.

- Time: `O(V + E)`
- Space: `O(V)`
- Use: minimum number of road segments

BFS differs from Dijkstra because edge weights are ignored. A route with fewer roads can have a larger total distance.

### Yen's K-Shortest Paths

Yen finds the shortest path, then repeatedly generates candidate paths by removing a root path's relevant edge and root-path nodes for each spur position. Candidates are deduplicated and ordered by distance.

- Simple-path restriction prevents repeated city IDs.
- Filtered searches do not modify the original graph.
- If fewer than K paths exist, the function returns all available paths.

## Data Format

`data/cities.txt` uses one record per line:

```text
# Comment
CITY,0,Delhi
ROAD,0,1,250
```

- `CITY,id,name`
- `ROAD,sourceId,destinationId,distanceKm`

Malformed records, invalid IDs, negative or non-finite distances, duplicate names, duplicate roads, and missing files are rejected or reported.

## Build Instructions

Requirements:

- C++ compiler
- CMake 3.16 or newer
- Ninja or another supported generator

Windows MinGW example:

```powershell
cmake -S . -B build/cmake -G Ninja `
  -DCMAKE_CXX_COMPILER=C:\msys64\mingw64\bin\g++.exe
cmake --build build/cmake
```

Standard example:

```bash
mkdir build
cd build
cmake ..
cmake --build .
```

## Execution

From the project root:

```powershell
.\build\cmake\smart_route_finder.exe
```

Or run the executable produced in the build directory on your platform.

## Sample Output

```text
1. Display All Cities
2. Display Road Network
3. Find Shortest Route (Dijkstra)
4. Find K Shortest Alternative Routes
5. Find Route Using BFS
6. Check City Connectivity
7. View Direct Connections of a City
8. Exit
Enter your choice: 3
Enter source city ID: 0
Enter destination city ID: 10
Shortest route (Dijkstra): Delhi -> Meerut -> Haridwar -> Rishikesh
Distance: 210 km
```

## Testing

Tests cover graph operations, Dijkstra reconstruction and edge cases, BFS behavior, connectivity, Yen uniqueness and ordering, and graph preservation.

```bash
ctest --test-dir build/cmake --output-on-failure
```

Or:

```bash
cd build/cmake
ctest --output-on-failure
```

## Design Decisions

- Graph data is private; callers receive const neighbors or const city collections.
- Roads are bidirectional because the sample network models two-way roads.
- IDs provide stable vector indexes and reduce string comparisons during algorithms.
- Invalid routes use an empty `Route`; `isValid()` distinguishes this from a real route.
- Dijkstra and BFS remain separate from console input and output.
- Yen uses filtered graph searches rather than mutating `Graph` itself.

## Limitations

- Dataset distances are illustrative and not current or real road distances.
- There is no real-time traffic, GPS, or mapping integration.
- IDs must be in the loaded city dataset.
- Yen complexity grows significantly for dense graphs and large K.
- The application is console-only.

## Future Improvements

- Add JSON/CSV data loading
- Add directed-road support
- Add unit tests for every public operation
- Cache repeated routes
- Add colored terminal output
- Add logging and data-export features
- Add geographic coordinates or visualization
