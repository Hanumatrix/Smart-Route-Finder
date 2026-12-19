#pragma once

#include <cstddef>
#include <vector>

namespace smart_route {

class Route {
public:
    Route() = default;
    Route(std::vector<int> path, double totalDistance);

    const std::vector<int>& getPath() const;
    double getTotalDistance() const;
    bool isValid() const;

private:
    std::vector<int> path_;
    double totalDistance_ = 0.0;
};

} // namespace smart_route
