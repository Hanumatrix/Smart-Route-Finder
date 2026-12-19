#pragma once

#include <stdexcept>
#include <cmath>

namespace smart_route {

struct Edge {
    Edge(int destinationId, double distance);

    int destinationId;
    double distance;
};

inline Edge::Edge(int destinationId, double distance)
    : destinationId(destinationId), distance(distance) {
    if (distance < 0.0) {
        throw std::invalid_argument("Road distance cannot be negative");
    }
    if (!std::isfinite(distance)) {
        throw std::invalid_argument("Road distance must be finite");
    }
    if (destinationId < 0) {
        throw std::invalid_argument("Destination city ID cannot be negative");
    }
}

} // namespace smart_route
