cmake_minimum_required(VERSION 3.12)
project(NumericalIntegration LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(numerical_integration
    src/main.cpp
    src/Expression.cpp
    src/Integration.cpp
    src/Examples.cpp
    src/Results.cpp
    src/App.cpp
    src/Tests.cpp
)
target_include_directories(numerical_integration PRIVATE include)

enable_testing()
add_test(NAME integration_checks COMMAND numerical_integration --test)
