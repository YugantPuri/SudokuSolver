cmake_minimum_required(VERSION 3.10)
project(SudokuSFML CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

file(GLOB SRC "src/*.cpp")
include_directories(src)

# Try SFML 3 (CONFIG) then SFML 2 components
find_package(SFML 3 QUIET CONFIG)
if(SFML_FOUND)
    message(STATUS "Found SFML 3.x")
    add_executable(sudoku ${SRC})
    target_link_libraries(sudoku PRIVATE SFML::Graphics SFML::Window SFML::System)
else()
    message(STATUS "SFML 3.x not found; trying SFML 2.x")
    find_package(SFML 2 REQUIRED COMPONENTS graphics window system)
    add_executable(sudoku ${SRC})
    target_link_libraries(sudoku PRIVATE sfml-graphics sfml-window sfml-system)
endif()
