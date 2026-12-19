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

std::string pathKey(const std::vector<int>& path) {
    std::string key;
    for (int id : path) {
        key += std::to_string(id);
        key.push_back(',');
    }
    return key;
}

} // namespace

int main() {
    using namespace smart_route;

    Graph graph;
    graph.addCity(0, "A");
    graph.addCity(1, "B");
    graph.addCity(2, "C");
    graph.addCity(3, "D");
    graph.addRoad(0, 1, 1.0);
    graph.addRoad(1, 3, 1.0);
    graph.addRoad(0, 2, 2.0);
    graph.addRoad(2, 3, 2.0);
    graph.addRoad(0, 3, 10.0);

    RouteFinder finder;
    const std::size_t originalEdges = graph.getEdgeCount();
    const std::vector<Route> routes =
        finder.findKShortestPaths(graph, 0, 3, 10);

    check(routes.size() == 3,
          "Yen returns fewer than K routes when only three simple paths exist");

    std::unordered_set<std::string> unique;
    bool uniquePaths = true;
    bool ordered = true;
    double previousDistance = 0.0;
    for (std::size_t i = 0; i < routes.size(); ++i) {
        if (!unique.insert(pathKey(routes[i].getPath())).second) {
            uniquePaths = false;
        }
        if (i > 0 &&
            routes[i].getTotalDistance() < previousDistance) {
            ordered = false;
        }
        previousDistance = routes[i].getTotalDistance();
    }
    check(uniquePaths, "Yen does not return duplicate paths");
    check(ordered, "Yen returns paths in nondecreasing distance order");
    check(routes.size() >= 1 &&
              routes.front().getTotalDistance() == 2.0,
          "The shortest Yen route has the expected distance");
    check(graph.getEdgeCount() == originalEdges,
          "Yen leaves the original graph edge count unchanged");

    const std::vector<Route> zero =
        finder.findKShortestPaths(graph, 0, 3, 0);
    check(zero.empty(), "A K value of zero returns no routes");

    return failures == 0 ? 0 : 1;
}
