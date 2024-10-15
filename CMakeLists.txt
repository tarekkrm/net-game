link_directories(${CMAKE_SOURCE_DIR})
cmake_minimum_required(VERSION 3.3)
project(game_text C)
enable_testing()

set(CMAKE_C_FLAGS "-std=c99 -g -Wall")

add_executable(game_text game_text.c)
add_executable(game_test_tkrayem game_test_tkrayem.c)
add_executable(game_test_rabdo game_test_rabdo.c)
add_executable(game_test_cchafi game_test_cchafi.c)

target_link_librairies(game_test_cchafi libgame.a)
target_link_libraries(game_test_tkrayem libgame.a)
target_link_libraries(game_test_rabdo libgame.a)
target_link_libraries(game_text libgame.a)

add_test(test_tkrayem_dummy ./game_test_tkrayem dummy)
add_test(test_rabdo_dummy ./game_test_rabdo dummy)
add_test(test_cchafi_dummy ./game_test_cchafi dummy)

