cmake_minimum_required(VERSION 3.16)
project(Graph LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(graph_cli cli/main.cpp)
target_include_directories(graph_cli PRIVATE include)
target_compile_options(graph_cli PRIVATE -Wall -Wextra -Wpedantic)

find_package(Catch2 3 REQUIRED)

add_executable(graph_tests tests/test_graph.cpp)
target_include_directories(graph_tests PRIVATE include)
target_compile_options(graph_tests PRIVATE -Wall -Wextra -Wpedantic --coverage -O0 -g)
target_link_libraries(graph_tests PRIVATE Catch2::Catch2WithMain)
target_link_options(graph_tests PRIVATE --coverage)

enable_testing()
add_test(NAME GraphTests COMMAND graph_tests)
