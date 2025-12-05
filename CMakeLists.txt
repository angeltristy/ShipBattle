cmake_minimum_requireD(VERSION 3.15)

project(Shipbattle C)

set(CAME_C_STANDARD 11)
set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -Wall -Wextra -D_DEFAULT_SOURCE")

add_library(rn SHARED rand_num.c)
set_target_properties(rn PROPERTIES OUTPUT_NAME "rn") 

add_executable(shipbattle shipbattle.c gameboard.c gameplay.c)

target_link_libraries(shipbattle rn)

