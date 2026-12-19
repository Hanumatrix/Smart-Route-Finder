#pragma once

#include "Graph.h"
#include "RouteFinder.h"

#include <string>

namespace smart_route {

class Application {
public:
    int run();

private:
    Graph graph_;
    RouteFinder routeFinder_;

    bool loadData(const std::string& filePath);
    void displayMenu() const;
    void displayRoute(const Route& route, const std::string& label) const;
    bool readInt(const std::string& prompt, int& value) const;
};

} // namespace smart_route
