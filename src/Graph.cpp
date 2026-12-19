#include "Graph.h"

#include <cmath>
#include <iostream>
#include <queue>
#include <sstream>
#include <unordered_set>

namespace smart_route {

bool Graph::addCity(const std::string& name) {
    if (name.empty() || hasCity(name)) {
        return false;
    }
    const int id = static_cast<int>(cities_.size());
    return addCity(id, name);
}

bool Graph::addCity(int id, const std::string& name) {
    if (name.empty() || id < 0 || hasCity(name) || isValidId(id)) {
        return false;
    }

    if (id >= static_cast<int>(cities_.size())) {
        cities_.resize(static_cast<std::size_t>(id) + 1);
        adjacency_.resize(static_cast<std::size_t>(id) + 1);

        for (std::size_t i = 0; i < cities_.size(); ++i) {
            if (!cities_[i].getName().empty()) {
                cityIds_[cities_[i].getName()] = cities_[i].getId();
            }
        }
    }

    cities_[static_cast<std::size_t>(id)] = City(id, name);
    adjacency_[static_cast<std::size_t>(id)].clear();
    cityIds_[name] = id;
    return true;
}

bool Graph::addRoad(int sourceId, int destinationId, double distance) {
    if (!isValidId(sourceId) || !isValidId(destinationId) ||
        sourceId == destinationId || distance < 0.0 ||
        !std::isfinite(distance)) {
        return false;
    }

    for (const Edge& edge : adjacency_[static_cast<std::size_t>(sourceId)]) {
        if (edge.destinationId == destinationId) {
            return false;
        }
    }

    adjacency_[static_cast<std::size_t>(sourceId)].emplace_back(destinationId, distance);
    adjacency_[static_cast<std::size_t>(destinationId)].emplace_back(sourceId, distance);
    return true;
}

bool Graph::hasCity(int id) const {
    return isValidId(id);
}

bool Graph::hasCity(const std::string& name) const {
    return cityIds_.find(name) != cityIds_.end();
}

int Graph::getCityId(const std::string& name) const {
    const auto it = cityIds_.find(name);
    return it == cityIds_.end() ? -1 : it->second;
}

std::string Graph::getCityName(int id) const {
    if (!isValidId(id)) {
        return {};
    }
    return cities_[static_cast<std::size_t>(id)].getName();
}

const std::vector<City>& Graph::getAllCities() const {
    return cities_;
}

const std::vector<Edge>& Graph::getNeighbors(int id) const {
    static const std::vector<Edge> empty;
    if (!isValidId(id)) {
        return empty;
    }
    return adjacency_[static_cast<std::size_t>(id)];
}

std::size_t Graph::getVertexCount() const {
    return cityIds_.size();
}

std::size_t Graph::getEdgeCount() const {
    std::size_t directedEdgeCount = 0;
    for (const auto& neighbors : adjacency_) {
        directedEdgeCount += neighbors.size();
    }
    return directedEdgeCount / 2;
}

bool Graph::isConnected() const {
    if (cityIds_.empty()) {
        return true;
    }

    int start = -1;
    for (std::size_t i = 0; i < cities_.size(); ++i) {
        if (hasCity(static_cast<int>(i))) {
            start = static_cast<int>(i);
            break;
        }
    }
    if (start < 0) {
        return true;
    }

    std::queue<int> pending;
    std::unordered_set<int> visited;
    pending.push(start);
    visited.insert(start);

    while (!pending.empty()) {
        const int current = pending.front();
        pending.pop();
        for (const Edge& edge : adjacency_[static_cast<std::size_t>(current)]) {
            if (visited.insert(edge.destinationId).second) {
                pending.push(edge.destinationId);
            }
        }
    }
    return visited.size() == cityIds_.size();
}

void Graph::displayCities() const {
    std::cout << "Available cities:\n";
    for (const City& city : cities_) {
        if (!city.getName().empty()) {
            std::cout << "  [" << city.getId() << "] " << city.getName() << '\n';
        }
    }
}

void Graph::displayRoadNetwork() const {
    std::cout << "Road network (bidirectional, distances in km):\n";
    std::unordered_set<std::string> displayed;
    for (const City& city : cities_) {
        if (city.getName().empty()) {
            continue;
        }
        for (const Edge& edge : adjacency_[static_cast<std::size_t>(city.getId())]) {
            if (city.getId() >= edge.destinationId) {
                continue;
            }
            std::ostringstream label;
            label << city.getId() << '-' << edge.destinationId;
            if (displayed.insert(label.str()).second) {
                std::cout << "  " << city.getName() << " -- "
                          << getCityName(edge.destinationId) << " : "
                          << edge.distance << " km\n";
            }
        }
    }
}

bool Graph::isValidId(int id) const {
    if (id < 0 || static_cast<std::size_t>(id) >= cities_.size()) {
        return false;
    }
    return !cities_[static_cast<std::size_t>(id)].getName().empty();
}

} // namespace smart_route
