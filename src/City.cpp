#include "City.h"

#include <stdexcept>
#include <utility>

namespace smart_route {

City::City(int id, std::string name)
    : id_(id), name_(std::move(name)) {
    if (id < 0) {
        throw std::invalid_argument("City ID cannot be negative");
    }
    if (name_.empty()) {
        throw std::invalid_argument("City name cannot be empty");
    }
}

int City::getId() const {
    return id_;
}

const std::string& City::getName() const {
    return name_;
}

} // namespace smart_route
