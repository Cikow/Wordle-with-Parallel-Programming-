cmake_minimum_required(VERSION 3.16)
project(WordleParallel VERSION 1.0.0 LANGUAGES CXX)

# Set C++ standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Find OpenMP package
find_package(OpenMP REQUIRED)

# Include directories
include_directories(include)

# Add executable
add_executable(wordle_server
    src/main.cpp
    src/game_engine.cpp
    src/word_manager.cpp
    src/web_server.cpp
)

# Link libraries
target_link_libraries(wordle_server 
    PRIVATE 
    OpenMP::OpenMP_CXX
)

# Copy web assets and data
file(COPY ${CMAKE_SOURCE_DIR}/web DESTINATION ${CMAKE_BINARY_DIR})
file(COPY ${CMAKE_SOURCE_DIR}/data DESTINATION ${CMAKE_BINARY_DIR})