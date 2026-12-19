#pragma once

#include <string>

namespace smart_route {

class City {
public:
    City() = default;
    City(int id, std::string name);

    int getId() const;
    const std::string& getName() const;

private:
    int id_ = -1;
    std::string name_;
};

} // namespace smart_route
