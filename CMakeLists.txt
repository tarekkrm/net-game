link_directories(${CMAKE_SOURCE_DIR})
cmake_minimum_required(VERSION 3.3)
project(game_text C)
include(CTest)
enable_testing()

set(CMAKE_C_FLAGS "-std=c99 -g -Wall")

add_executable(game_text game_text.c)
add_executable(game_test_tkrayem game_test_tkrayem.c)
add_executable(game_test_rabdo game_test_rabdo.c)
add_executable(game_test_cchafi game_test_cchafi.c)

target_link_libraries(game_test_cchafi libgame.a)
target_link_libraries(game_test_tkrayem libgame.a)
target_link_libraries(game_test_rabdo libgame.a)
target_link_libraries(game_text libgame.a)

add_test(test_tkrayem_dummy ./game_test_tkrayem dummy)
add_test(test_rabdo_dummy ./game_test_rabdo dummy)
add_test(test_cchafi_dummy ./game_test_cchafi dummy)


add_test(test_tkrayem_set_piece_shape ./game_test_tkrayem set_piece_shape)
add_test(test_tkrayem_set_piece_orientation ./game_test_tkrayem set_piece_orientation)
add_test(test_tkrayem_play_move ./game_test_tkrayem play_move)
add_test(test_tkrayem_is_well_paired ./game_test_tkrayem is_well_paired)
add_test(test_tkrayem_is_connected ./game_test_tkrayem is_connected)

add_test(test_rabdo_new_empty ./game_test_rabdo new_empty)
add_test(test_rabdo_new ./game_test_rabdo new)
add_test(test_rabdo_delete ./game_test_rabdo delete)
add_test(test_rabdo_equal ./game_test_rabdo equal)
add_test(test_rabdo_won ./game_test_rabdo won)
add_test(test_rabdo_shuffle_orientation ./game_test_rabdo shuffle_orientation)
add_test(test_rabdo_get_piece_orientation ./game_test_rabdo get_piece_orientation)