
cmake_minimum_required(VERSION 3.16)

project(P4CampusLink CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_compile_options(-O2 -Wall -Wextra -Wpedantic)

include_directories(include)

# Part 1: Quick Find and Weighted Quick Union
add_executable(union_find_app
    src/union_find_app.cpp
)

# Part 2: Directed Communication Graph
add_executable(directed_graph_app
    src/directed_graph_app.cpp
)

# Part 3: Campus Communication Network Analyzer
add_executable(network_app
    src/network_app.cpp
)

# Part 4: Huffman Broadcast Compressor
# Students create this file using RCAC GenAI Studio.
# Do not require it to exist at the start of the project.
if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/src/huffman_broadcast.cpp")
    add_executable(huffman_broadcast
        src/huffman_broadcast.cpp
    )
endif()
