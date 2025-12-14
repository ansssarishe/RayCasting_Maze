cmake_minimum_required(VERSION 3.20)
project(RayCasting)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

list(APPEND CMAKE_PREFIX_PATH "/opt/homebrew")

find_package(SFML REQUIRED COMPONENTS Graphics Window System)

add_executable(RayCasting src/main.cpp)
target_link_libraries(RayCasting PRIVATE SFML::Graphics SFML::Window SFML::System)