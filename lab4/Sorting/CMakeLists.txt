cmake_minimum_required(VERSION 3.16)
project(Sorting LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_library(sorting_lib src/Product.cpp)
target_include_directories(sorting_lib PUBLIC include)
target_compile_options(sorting_lib PRIVATE -Wall -Wextra -Wpedantic)

add_executable(sorting_cli cli/main.cpp)
target_link_libraries(sorting_cli PRIVATE sorting_lib)
target_compile_options(sorting_cli PRIVATE -Wall -Wextra -Wpedantic)

find_package(Catch2 3 REQUIRED)

add_library(sorting_lib_cov STATIC src/Product.cpp)
target_include_directories(sorting_lib_cov PUBLIC include)
target_compile_options(sorting_lib_cov PRIVATE -Wall -Wextra -Wpedantic --coverage -O0 -g)
target_link_options(sorting_lib_cov INTERFACE --coverage)

add_executable(sorting_tests tests/test_sorting.cpp)
target_link_libraries(sorting_tests PRIVATE sorting_lib_cov Catch2::Catch2WithMain)
target_compile_options(sorting_tests PRIVATE -Wall -Wextra -Wpedantic --coverage -O0 -g)

enable_testing()
add_test(NAME SortingTests COMMAND sorting_tests)
