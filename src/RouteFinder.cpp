#include "RouteFinder.h"

#include <algorithm>
#include <cstddef>
#include <cmath>
#include <limits>
#include <queue>
#include <set>
#include <string>
#include <unordered_set>
#include <utility>
#include <vector>

namespace smart_route {

namespace {

std::string pathKey(const std::vector<int>& path) {
    std::string key;
    for (int id : path) {
        key += std::to_string(id);
        key.push_back(',');
    }
    return key;
}

} // namespace

Route RouteFinder::dijkstra(
    const Graph& graph,
    int sourceId,
    int destinationId) const {
    if (!graph.hasCity(sourceId) || !graph.hasCity(destinationId)) {
        return Route{};
    }

    if (sourceId == destinationId) {
        return Route{{sourceId}, 0.0};
    }

    const std::size_t vertexCount = graph.getAllCities().size();
    const double infinity = std::numeric_limits<double>::infinity();
    std::vector<double> distances(vertexCount, infinity);
    std::vector<int> parents(vertexCount, -1);
    std::vector<bool> finalized(vertexCount, false);

    using QueueEntry = std::pair<double, int>;
    std::priority_queue<
        QueueEntry,
        std::vector<QueueEntry>,
        std::greater<QueueEntry>> pending;

    distances[static_cast<std::size_t>(sourceId)] = 0.0;
    pending.emplace(0.0, sourceId);

    while (!pending.empty()) {
        const auto [currentDistance, currentId] = pending.top();
        pending.pop();

        if (finalized[static_cast<std::size_t>(currentId)]) {
            continue;
        }
        if (currentDistance > distances[static_cast<std::size_t>(currentId)]) {
            continue;
        }
        finalized[static_cast<std::size_t>(currentId)] = true;

        if (currentId == destinationId) {
            break;
        }

        for (const Edge& edge : graph.getNeighbors(currentId)) {
            const int neighborId = edge.destinationId;
            if (!graph.hasCity(neighborId) || edge.distance < 0.0 ||
                !std::isfinite(edge.distance)) {
                continue;
            }

            const double candidate =
                distances[static_cast<std::size_t>(currentId)] + edge.distance;
            if (candidate < distances[static_cast<std::size_t>(neighborId)]) {
                distances[static_cast<std::size_t>(neighborId)] = candidate;
                parents[static_cast<std::size_t>(neighborId)] = currentId;
                pending.emplace(candidate, neighborId);
            }
        }
    }

    if (!std::isfinite(distances[static_cast<std::size_t>(destinationId)])) {
        return Route{};
    }

    std::vector<int> path = reconstructPath(
        parents,
        sourceId,
        destinationId);
    if (path.empty()) {
        return Route{};
    }
    return Route{std::move(path),
                 distances[static_cast<std::size_t>(destinationId)]};
}

Route RouteFinder::bfsShortestPath(
    const Graph& graph,
    int sourceId,
    int destinationId) const {
    if (!graph.hasCity(sourceId) || !graph.hasCity(destinationId)) {
        return Route{};
    }
    if (sourceId == destinationId) {
        return Route{{sourceId}, 0.0};
    }

    const std::size_t vertexCount = graph.getAllCities().size();
    std::vector<int> parents(vertexCount, -1);
    std::vector<bool> visited(vertexCount, false);
    std::queue<int> pending;

    visited[static_cast<std::size_t>(sourceId)] = true;
    pending.push(sourceId);

    while (!pending.empty()) {
        const int current = pending.front();
        pending.pop();

        if (current == destinationId) {
            break;
        }
        for (const Edge& edge : graph.getNeighbors(current)) {
            const int neighbor = edge.destinationId;
            if (!visited[static_cast<std::size_t>(neighbor)]) {
                visited[static_cast<std::size_t>(neighbor)] = true;
                parents[static_cast<std::size_t>(neighbor)] = current;
                pending.push(neighbor);
            }
        }
    }

    if (!visited[static_cast<std::size_t>(destinationId)]) {
        return Route{};
    }
    std::vector<int> path = reconstructPath(parents, sourceId, destinationId);
    if (path.empty()) {
        return Route{};
    }
    const double distance = calculatePathDistance(graph, path);
    return distance >= 0.0 ? Route{std::move(path), distance} : Route{};
}

std::vector<Route> RouteFinder::findKShortestPaths(
    const Graph& graph,
    int sourceId,
    int destinationId,
    std::size_t k) const {
    std::vector<Route> accepted;
    if (k == 0 || !graph.hasCity(sourceId) || !graph.hasCity(destinationId)) {
        return accepted;
    }

    const Route initial = dijkstra(graph, sourceId, destinationId);
    if (!initial.isValid()) {
        return accepted;
    }
    accepted.push_back(initial);

    std::vector<Route> candidates;

    while (accepted.size() < k) {
        const std::vector<int>& previousPath = accepted.back().getPath();
        std::unordered_set<std::string> acceptedKeys;
        for (const Route& route : accepted) {
            acceptedKeys.insert(pathKey(route.getPath()));
        }

        for (std::size_t spurIndex = 0;
             spurIndex + 1 < previousPath.size();
             ++spurIndex) {
            const int spurNode = previousPath[spurIndex];
            std::vector<int> rootPath(
                previousPath.begin(),
                previousPath.begin() +
                    static_cast<std::ptrdiff_t>(spurIndex + 1));

            std::unordered_set<int> removedNodes;
            removedNodes.insert(rootPath.begin(), rootPath.end() - 1);

            std::unordered_set<std::string> removedEdges;
            for (const Route& route : accepted) {
                const std::vector<int>& acceptedPath = route.getPath();
                if (acceptedPath.size() <= spurIndex + 1) {
                    continue;
                }
                bool sharesRoot = true;
                for (std::size_t i = 0; i <= spurIndex; ++i) {
                    if (acceptedPath[i] != rootPath[i]) {
                        sharesRoot = false;
                        break;
                    }
                }
                if (sharesRoot) {
                    const int first = acceptedPath[spurIndex];
                    const int second = acceptedPath[spurIndex + 1];
                    const int low = std::min(first, second);
                    const int high = std::max(first, second);
                    removedEdges.insert(
                        std::to_string(low) + ":" + std::to_string(high));
                }
            }

            const std::size_t vertexCount = graph.getAllCities().size();
            const double infinity = std::numeric_limits<double>::infinity();
            std::vector<double> distances(vertexCount, infinity);
            std::vector<int> parents(vertexCount, -1);
            using QueueEntry = std::pair<double, int>;
            std::priority_queue<
                QueueEntry,
                std::vector<QueueEntry>,
                std::greater<QueueEntry>> pending;

            distances[static_cast<std::size_t>(spurNode)] = 0.0;
            pending.emplace(0.0, spurNode);

            while (!pending.empty()) {
                const auto [currentDistance, current] = pending.top();
                pending.pop();
                if (currentDistance >
                    distances[static_cast<std::size_t>(current)]) {
                    continue;
                }
                if (current == destinationId) {
                    break;
                }
                if (removedNodes.count(current) != 0 &&
                    current != spurNode) {
                    continue;
                }

                for (const Edge& edge : graph.getNeighbors(current)) {
                    if (removedNodes.count(edge.destinationId) != 0) {
                        continue;
                    }
                    const int low = std::min(current, edge.destinationId);
                    const int high = std::max(current, edge.destinationId);
                    if (removedEdges.count(
                            std::to_string(low) + ":" +
                            std::to_string(high)) != 0) {
                        continue;
                    }

                    const double candidate =
                        distances[static_cast<std::size_t>(current)] +
                        edge.distance;
                    if (candidate <
                        distances[static_cast<std::size_t>(
                            edge.destinationId)]) {
                        distances[static_cast<std::size_t>(
                            edge.destinationId)] = candidate;
                        parents[static_cast<std::size_t>(
                            edge.destinationId)] = current;
                        pending.emplace(candidate, edge.destinationId);
                    }
                }
            }

            if (!std::isfinite(
                    distances[static_cast<std::size_t>(destinationId)])) {
                continue;
            }

            std::vector<int> spurPath =
                reconstructPath(parents, spurNode, destinationId);
            if (spurPath.empty()) {
                continue;
            }

            std::vector<int> completePath(rootPath.begin(), rootPath.end() - 1);
            completePath.insert(
                completePath.end(),
                spurPath.begin(),
                spurPath.end());

            const double completeDistance =
                calculatePathDistance(graph, completePath);
            if (completeDistance < 0.0) {
                continue;
            }

            const std::string key = pathKey(completePath);
            if (acceptedKeys.count(key) != 0) {
                continue;
            }
            bool alreadyCandidate = false;
            for (const Route& candidate : candidates) {
                if (pathKey(candidate.getPath()) == key) {
                    alreadyCandidate = true;
                    break;
                }
            }
            if (!alreadyCandidate) {
                candidates.emplace_back(completePath, completeDistance);
            }
        }

        if (candidates.empty()) {
            break;
        }

        std::sort(
            candidates.begin(),
            candidates.end(),
            [](const Route& left, const Route& right) {
                if (left.getTotalDistance() != right.getTotalDistance()) {
                    return left.getTotalDistance() < right.getTotalDistance();
                }
                return left.getPath() < right.getPath();
            });

        bool selected = false;
        for (std::size_t i = 0; i < candidates.size(); ++i) {
            if (acceptedKeys.count(pathKey(candidates[i].getPath())) == 0) {
                accepted.push_back(candidates[i]);
                candidates.erase(candidates.begin() +
                                 static_cast<std::ptrdiff_t>(i));
                selected = true;
                break;
            }
        }
        if (!selected) {
            break;
        }
    }

    return accepted;
}

std::vector<int> RouteFinder::reconstructPath(
    const std::vector<int>& parents,
    int sourceId,
    int destinationId) const {
    if (sourceId < 0 || destinationId < 0 ||
        static_cast<std::size_t>(sourceId) >= parents.size() ||
        static_cast<std::size_t>(destinationId) >= parents.size()) {
        return {};
    }

    std::vector<int> reversed;
    int current = destinationId;
    std::unordered_set<int> visited;

    while (current >= 0) {
        if (!visited.insert(current).second) {
            return {};
        }
        reversed.push_back(current);
        if (current == sourceId) {
            break;
        }
        current = parents[static_cast<std::size_t>(current)];
    }

    if (reversed.back() != sourceId) {
        return {};
    }
    std::reverse(reversed.begin(), reversed.end());
    return reversed;
}

double RouteFinder::calculatePathDistance(
    const Graph& graph,
    const std::vector<int>& path) const {
    if (!validatePath(graph, path)) {
        return -1.0;
    }
    if (path.size() == 1) {
        return 0.0;
    }

    double total = 0.0;
    for (std::size_t i = 0; i + 1 < path.size(); ++i) {
        bool found = false;
        for (const Edge& edge : graph.getNeighbors(path[i])) {
            if (edge.destinationId == path[i + 1]) {
                total += edge.distance;
                found = true;
                break;
            }
        }
        if (!found) {
            return -1.0;
        }
    }
    return total;
}

bool RouteFinder::validatePath(
    const Graph& graph,
    const std::vector<int>& path) const {
    if (path.empty()) {
        return false;
    }

    std::unordered_set<int> uniqueIds;
    for (int id : path) {
        if (!graph.hasCity(id) || !uniqueIds.insert(id).second) {
            return false;
        }
    }

    for (std::size_t i = 0; i + 1 < path.size(); ++i) {
        bool connected = false;
        for (const Edge& edge : graph.getNeighbors(path[i])) {
            if (edge.destinationId == path[i + 1]) {
                connected = true;
                break;
            }
        }
        if (!connected) {
            return false;
        }
    }
    return true;
}

} // namespace smart_route
