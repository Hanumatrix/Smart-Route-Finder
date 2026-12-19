#include "Route.h"

#include <cmath>
#include <utility>
#include <unordered_set>

namespace smart_route {

Route::Route(std::vector<int> path, double totalDistance)
    : path_(std::move(path)), totalDistance_(totalDistance) {}

const std::vector<int>& Route::getPath() const {
    return path_;
}

double Route::getTotalDistance() const {
    return totalDistance_;
}

bool Route::isValid() const {
    if (path_.empty() || !std::isfinite(totalDistance_) || totalDistance_ < 0.0) {
        return false;
    }
    std::unordered_set<int> uniqueIds;
    for (int id : path_) {
        if (id < 0 || !uniqueIds.insert(id).second) {
            return false;
        }
    }
    return true;
}

} // namespace smart_route
