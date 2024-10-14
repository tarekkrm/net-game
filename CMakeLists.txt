link_directories(${CMAKE_SOURCE_DIR})
cmake_minimum_required(VERSION 3.3)
project(game_text C)
enable_testing()

set(CMAKE_C_FLAGS "-std=c99 -g -Wall")

add_executable(game_text game_text.c)
add_test(test_tkrayem_dummy ./game_test_tkrayem dummy)

target_link_libraries(game_text libgame.a)
