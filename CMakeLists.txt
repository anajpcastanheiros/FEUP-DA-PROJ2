cmake_minimum_required(VERSION 3.10)
project(PalletPackingOptimizer)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)

# Add source files
set(SOURCES
        src/main.cpp
        src/Menu.cpp
        src/Data.cpp
        src/Algorithms.cpp
        src/PerformanceEvaluator.cpp
        src/BatchEvaluator.cpp
)

add_executable(App ${SOURCES})
