cmake_minimum_required(VERSION 3.12)
project(smth C)

set(CMAKE_C_STANDARD 23)
find_package(raylib REQUIRED)

set (SOURCES
    src/main.c
    utils/vector.c
    utils/guess.c
)

add_executable(${PROJECT_NAME} ${SOURCES})
target_link_libraries(${PROJECT_NAME} raylib)
target_include_directories(${PROJECT_NAME} PRIVATE 
    src
    utils
    data
)

