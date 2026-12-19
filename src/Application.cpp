#include "Application.h"

#include <cctype>
#include <fstream>
#include <iostream>
#include <limits>
#include <sstream>
#include <string>

namespace smart_route {

int Application::run() {
    if (!loadData("data/cities.txt")) {
        std::cerr << "Failed to load data/cities.txt. The application cannot continue.\n";
        return 1;
    }

    for (;;) {
        displayMenu();
        int choice = 0;
        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid input. Enter a number from 1 to 8.\n";
            continue;
        }
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        if (choice == 1) {
            graph_.displayCities();
        } else if (choice == 2) {
            graph_.displayRoadNetwork();
        } else if (choice == 3) {
            int source = -1;
            int destination = -1;
            if (readInt("Enter source city ID: ", source) &&
                readInt("Enter destination city ID: ", destination)) {
                displayRoute(routeFinder_.dijkstra(graph_, source, destination),
                             "Shortest route (Dijkstra)");
            }
        } else if (choice == 4) {
            int source = -1;
            int destination = -1;
            int k = 0;
            if (readInt("Enter source city ID: ", source) &&
                readInt("Enter destination city ID: ", destination) &&
                readInt("Enter number of routes: ", k)) {
                if (k <= 0) {
                    std::cout << "K must be greater than zero.\n";
                } else {
                    const std::vector<Route> routes =
                        routeFinder_.findKShortestPaths(
                            graph_,
                            source,
                            destination,
                            static_cast<std::size_t>(k));
                    if (routes.empty()) {
                        std::cout << "No valid routes exist.\n";
                    } else {
                        for (std::size_t i = 0; i < routes.size(); ++i) {
                            displayRoute(routes[i],
                                         "Route " + std::to_string(i + 1));
                        }
                    }
                }
            }
        } else if (choice == 5) {
            int source = -1;
            int destination = -1;
            if (readInt("Enter source city ID: ", source) &&
                readInt("Enter destination city ID: ", destination)) {
                displayRoute(routeFinder_.bfsShortestPath(graph_, source, destination),
                             "Shortest route (BFS)");
            }
        } else if (choice == 6) {
            int first = -1;
            int second = -1;
            if (readInt("Enter first city ID: ", first) &&
                readInt("Enter second city ID: ", second)) {
                if (!graph_.hasCity(first) || !graph_.hasCity(second)) {
                    std::cout << "One or both city IDs are invalid.\n";
                } else {
                    Route route = routeFinder_.bfsShortestPath(graph_, first, second);
                    std::cout << (route.isValid()
                                      ? "The cities are connected.\n"
                                      : "The cities are not connected.\n");
                }
            }
        } else if (choice == 7) {
            int cityId = -1;
            if (readInt("Enter city ID: ", cityId)) {
                if (!graph_.hasCity(cityId)) {
                    std::cout << "Invalid city ID.\n";
                } else {
                    std::cout << "Direct connections from "
                              << graph_.getCityName(cityId) << ":\n";
                    const auto& neighbors = graph_.getNeighbors(cityId);
                    if (neighbors.empty()) {
                        std::cout << "  No direct connections.\n";
                    }
                    for (const Edge& edge : neighbors) {
                        std::cout << "  " << graph_.getCityName(edge.destinationId)
                                  << " [" << edge.destinationId << "] - "
                                  << edge.distance << " km\n";
                    }
                }
            }
        } else if (choice == 8) {
            std::cout << "Goodbye.\n";
            return 0;
        } else {
            std::cout << "Invalid choice. Enter a number from 1 to 8.\n";
        }
    }
}

bool Application::loadData(const std::string& filePath) {
    std::ifstream input(filePath);
    if (!input.is_open()) {
        return false;
    }

    std::string line;
    std::size_t lineNumber = 0;
    bool loadSucceeded = true;
    while (std::getline(input, line)) {
        ++lineNumber;
        if (line.empty() || line.front() == '#') {
            continue;
        }

        std::stringstream parser(line);
        std::string type;
        std::getline(parser, type, ',');

        if (type == "CITY") {
            std::string idText;
            std::string name;
            if (!std::getline(parser, idText, ',') ||
                !std::getline(parser, name)) {
                std::cerr << "Malformed CITY record at line " << lineNumber << '\n';
                loadSucceeded = false;
                continue;
            }

            try {
                const int id = std::stoi(idText);
                if (!graph_.addCity(id, name)) {
                    std::cerr << "Invalid or duplicate city at line "
                              << lineNumber << ": " << name << '\n';
                    loadSucceeded = false;
                }
            } catch (const std::exception&) {
                std::cerr << "Invalid city ID at line " << lineNumber << '\n';
                loadSucceeded = false;
            }
        } else if (type == "ROAD") {
            std::string sourceText;
            std::string destinationText;
            std::string distanceText;
            if (!std::getline(parser, sourceText, ',') ||
                !std::getline(parser, destinationText, ',') ||
                !std::getline(parser, distanceText)) {
                std::cerr << "Malformed ROAD record at line " << lineNumber << '\n';
                loadSucceeded = false;
                continue;
            }

            try {
                const int source = std::stoi(sourceText);
                const int destination = std::stoi(destinationText);
                const double distance = std::stod(distanceText);
                if (!graph_.addRoad(source, destination, distance)) {
                    std::cerr << "Invalid road at line " << lineNumber << '\n';
                    loadSucceeded = false;
                }
            } catch (const std::exception&) {
                std::cerr << "Invalid ROAD values at line " << lineNumber << '\n';
                loadSucceeded = false;
            }
        } else {
            std::cerr << "Unknown record type at line " << lineNumber << '\n';
            loadSucceeded = false;
        }
    }

    if (!loadSucceeded || graph_.getVertexCount() == 0) {
        return false;
    }
    return true;
}

void Application::displayMenu() const {
    std::cout
        << "\n1. Display All Cities\n"
        << "2. Display Road Network\n"
        << "3. Find Shortest Route (Dijkstra)\n"
        << "4. Find K Shortest Alternative Routes\n"
        << "5. Find Route Using BFS\n"
        << "6. Check City Connectivity\n"
        << "7. View Direct Connections of a City\n"
        << "8. Exit\n"
        << "Enter your choice: ";
}

void Application::displayRoute(const Route& route, const std::string& label) const {
    if (!route.isValid()) {
        std::cout << "No valid route exists.\n";
        return;
    }

    std::cout << label << ": ";
    for (std::size_t i = 0; i < route.getPath().size(); ++i) {
        if (i > 0) {
            std::cout << " -> ";
        }
        std::cout << graph_.getCityName(route.getPath()[i]);
    }
    std::cout << "\nDistance: " << route.getTotalDistance() << " km\n";
}

bool Application::readInt(const std::string& prompt, int& value) const {
    std::cout << prompt;
    if (!(std::cin >> value)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid integer input.\n";
        return false;
    }
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    return true;
}

} // namespace smart_route
