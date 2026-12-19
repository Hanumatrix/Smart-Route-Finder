#include "Graph.h"
#include "RouteFinder.h"

#include <iostream>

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

} // namespace

int main() {
    using namespace smart_route;

    Graph graph;
    for (int id = 0; id < 5; ++id) {
        graph.addCity(id, "City" + std::to_string(id));
    }
    graph.addRoad(0, 1, 1.0);
    graph.addRoad(1, 2, 1.0);
    graph.addRoad(0, 2, 10.0);
    graph.addRoad(2, 3, 2.0);
    graph.addRoad(3, 4, 100.0);

    RouteFinder finder;
    const Route weighted = finder.dijkstra(graph, 0, 2);
    check(weighted.isValid(), "Dijkstra finds a reachable route");
    check(weighted.getTotalDistance() == 2.0,
          "Dijkstra selects the minimum weighted distance");
    check(weighted.getPath().size() == 3 &&
              weighted.getPath()[0] == 0 &&
              weighted.getPath()[1] == 1 &&
              weighted.getPath()[2] == 2,
          "Dijkstra reconstructs the weighted shortest path");

    const Route same = finder.dijkstra(graph, 1, 1);
    check(same.isValid() && same.getTotalDistance() == 0.0 &&
              same.getPath() == std::vector<int>{1},
          "Source equal to destination returns a zero-distance route");

    Graph disconnected;
    disconnected.addCity(0, "A");
    disconnected.addCity(1, "B");
    disconnected.addCity(2, "C");
    disconnected.addRoad(0, 1, 5.0);

    const Route unreachable = finder.dijkstra(disconnected, 0, 2);
    check(!unreachable.isValid(), "Unreachable destination returns an invalid route");
    check(!finder.dijkstra(disconnected, -1, 2).isValid(),
          "Invalid source ID is rejected");
    check(!finder.dijkstra(disconnected, 0, 99).isValid(),
          "Invalid destination ID is rejected");

    const std::vector<int> validPath{0, 1};
    const std::vector<int> invalidEdgePath{0, 2};
    check(finder.validatePath(disconnected, validPath),
          "A valid supplied path is accepted");
    check(!finder.validatePath(disconnected, invalidEdgePath),
          "A path with no corresponding edge is rejected");
    check(finder.calculatePathDistance(disconnected, validPath) == 5.0,
          "A supplied path distance is calculated correctly");
    check(finder.calculatePathDistance(disconnected, invalidEdgePath) < 0.0,
          "An invalid supplied path returns a negative distance");

    return failures == 0 ? 0 : 1;
}
