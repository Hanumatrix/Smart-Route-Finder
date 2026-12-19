#pragma once

#include "Graph.h"
#include "Route.h"

#include <vector>

namespace smart_route {

class RouteFinder {
public:
    Route dijkstra(const Graph& graph, int sourceId, int destinationId) const;
    Route bfsShortestPath(const Graph& graph, int sourceId, int destinationId) const;
    std::vector<Route> findKShortestPaths(
        const Graph& graph,
        int sourceId,
        int destinationId,
        std::size_t k) const;
    std::vector<int> reconstructPath(
        const std::vector<int>& parents,
        int sourceId,
        int destinationId) const;
    double calculatePathDistance(const Graph& graph, const std::vector<int>& path) const;
    bool validatePath(const Graph& graph, const std::vector<int>& path) const;
};

} // namespace smart_route
