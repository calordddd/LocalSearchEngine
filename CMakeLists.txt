cmake_minimum_required(VERSION 3.20)
project(LocalSearchEngine VERSION 0.1.0 LANGUAGES CXX)

# Require C++20
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED True)

# Add Include Directory
include_directories(include)

# Executable Target
add_executable(LocalSearchEngine
    src/main.cpp
    src/FileScanner.cpp
    src/IndexManager.cpp
    src/SearchEngine.cpp
)
