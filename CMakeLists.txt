cmake_minimum_required(VERSION 3.16)
project(SmartRouteFinder VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(MSVC)
    add_compile_options(/W4)
else()
    add_compile_options(-Wall -Wextra -Wpedantic)
endif()

add_library(smart_route_core
    src/City.cpp
    src/Graph.cpp
    src/Route.cpp
    src/RouteFinder.cpp
)
target_include_directories(smart_route_core PUBLIC include)

add_executable(smart_route_finder
    src/Application.cpp
    src/main.cpp
)
target_link_libraries(smart_route_finder PRIVATE smart_route_core)

enable_testing()

add_executable(test_routes tests/test_routes.cpp)
target_link_libraries(test_routes PRIVATE smart_route_core)
add_test(NAME routes COMMAND test_routes)

add_executable(test_dijkstra tests/test_dijkstra.cpp)
target_link_libraries(test_dijkstra PRIVATE smart_route_core)
add_test(NAME dijkstra COMMAND test_dijkstra)

add_executable(test_yen tests/test_yen.cpp)
target_link_libraries(test_yen PRIVATE smart_route_core)
add_test(NAME yen COMMAND test_yen)
