#pragma once

#include "City.h"
#include "Edge.h"

#include <string>
#include <unordered_map>
#include <vector>

namespace smart_route {

class Graph {
public:
    bool addCity(const std::string& name);
    bool addCity(int id, const std::string& name);
    bool addRoad(int sourceId, int destinationId, double distance);

    bool hasCity(int id) const;
    bool hasCity(const std::string& name) const;
    int getCityId(const std::string& name) const;
    std::string getCityName(int id) const;

    const std::vector<City>& getAllCities() const;
    const std::vector<Edge>& getNeighbors(int id) const;
    std::size_t getVertexCount() const;
    std::size_t getEdgeCount() const;
    bool isConnected() const;

    void displayCities() const;
    void displayRoadNetwork() const;

private:
    std::vector<City> cities_;
    std::vector<std::vector<Edge>> adjacency_;
    std::unordered_map<std::string, int> cityIds_;

    bool isValidId(int id) const;
};

} // namespace smart_route
