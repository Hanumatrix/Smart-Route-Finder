#include "Graph.h"
#include "RouteFinder.h"

#include <iostream>
#include <unordered_set>
#include <vector>

namespace {

int failures = 0;

void check(bool condition, const char* description) {
    if (condition) {
        std::cout << "[PASS] " << description << '\n';
    } else {
        std::cerr << "[FAIL] " << description << '\n';
        ++failures;
    }
}

std::string key(const std::vector<int>& path) {
    std::string result;
    for (int id : path) {
        result += std::to_string(id) + ",";
    }
    return result;
}

} // namespace

int main() {
    using namespace smart_route;

    Graph graph;
    check(graph.addCity("A"), "A city can be added");
    check(graph.addCity("B"), "A second city can be added");
    check(!graph.addCity("A"), "Duplicate city names are rejected");
    check(graph.addRoad(0, 1, 4.0), "A valid road can be added");
    check(!graph.addRoad(0, 1, -1.0), "A negative road distance is rejected");
    check(!graph.addRoad(0, 0, 1.0), "A self-loop is rejected");
    check(graph.getVertexCount() == 2, "The vertex count is correct");
    check(graph.getEdgeCount() == 1, "The edge count is correct");

    graph.addCity("C");
    graph.addRoad(0, 2, 2.0);
    graph.addRoad(2, 1, 1.0);

    RouteFinder finder;
    const Route dijkstra = finder.dijkstra(graph, 0, 1);
    check(dijkstra.isValid(), "Dijkstra finds a reachable destination");
    check(dijkstra.getTotalDistance() == 3.0,
          "Dijkstra finds the correct shortest distance");
    check(dijkstra.getPath() == std::vector<int>({0, 2, 1}),
          "Dijkstra reconstructs the shortest path");

    const Route same = finder.dijkstra(graph, 1, 1);
    check(same.isValid() && same.getTotalDistance() == 0.0,
          "Source equals destination is handled");

    graph.addCity("D");
    const Route unreachable = finder.dijkstra(graph, 0, 3);
    check(!unreachable.isValid(), "An unreachable destination is rejected");
    check(!finder.dijkstra(graph, -1, 1).isValid(),
          "Invalid city IDs are rejected");

    const Route bfs = finder.bfsShortestPath(graph, 0, 1);
    check(bfs.isValid(), "BFS finds a route");

    Graph weighted;
    weighted.addCity("A");
    weighted.addCity("B");
    weighted.addCity("C");
    weighted.addRoad(0, 1, 1.0);
    weighted.addRoad(1, 2, 1.0);
    weighted.addRoad(0, 2, 3.0);
    const Route weightedBfs =
        finder.bfsShortestPath(weighted, 0, 2);
    check(weightedBfs.getPath().size() == 2 &&
              weightedBfs.getPath()[0] == 0 &&
              weightedBfs.getPath()[1] == 2,
          "BFS minimizes number of edges rather than weighted distance");

    check(weighted.isConnected(), "A connected graph is detected");
    Graph disconnected;
    disconnected.addCity("A");
    disconnected.addCity("B");
    disconnected.addCity("C");
    disconnected.addRoad(0, 1, 1.0);
    check(!disconnected.isConnected(), "Disconnected components are detected");

    const std::vector<Route> yen =
        finder.findKShortestPaths(weighted, 0, 2, 5);
    check(!yen.empty(), "Yen returns at least one route");
    std::unordered_set<std::string> unique;
    bool uniquePaths = true;
    bool ordered = true;
    double previous = 0.0;
    for (std::size_t i = 0; i < yen.size(); ++i) {
        if (!unique.insert(key(yen[i].getPath())).second) {
            uniquePaths = false;
        }
        if (i > 0 && yen[i].getTotalDistance() < previous) {
            ordered = false;
        }
        previous = yen[i].getTotalDistance();
    }
    check(uniquePaths, "Yen routes are unique");
    check(ordered, "Yen routes are ordered by distance");
    check(finder.findKShortestPaths(weighted, 0, 2, 0).empty(),
          "Yen rejects a zero route count");

    const std::size_t edgeCountBefore = weighted.getEdgeCount();
    finder.findKShortestPaths(weighted, 0, 2, 3);
    check(weighted.getEdgeCount() == edgeCountBefore,
          "Yen leaves the graph unchanged");

    return failures == 0 ? 0 : 1;
}
