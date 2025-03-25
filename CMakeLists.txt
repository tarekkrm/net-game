link_directories(${CMAKE_SOURCE_DIR})
cmake_minimum_required(VERSION 3.3)
project(game_text C)
include(CTest)
include(sdl2.cmake)
message(STATUS "SDL2 include dir: ${SDL2_ALL_INC}")
message(STATUS "SDL2 all libraries: ${SDL2_ALL_LIBS}")

enable_testing()

set(CMAKE_C_FLAGS "-std=c99 -g -Wall --coverage")

add_library(game STATIC game.c game_aux.c game_ext.c queue.c game_tools.c)
add_library(queue queue.c)



include_directories(${SDL2_ALL_INC})


add_executable(game_text game_text.c)
add_executable(game_test_tkrayem game_test_tkrayem.c)
add_executable(game_test_rabdo game_test_rabdo.c)
add_executable(game_test_cchafi game_test_cchafi.c)
add_executable(game_test_v2 game_test_v2.c)
add_executable(test_queue test_queue.c)
add_executable(game_test_tools game_test_tools.c)
add_executable(game_random game_random.c)
add_executable(game_solve game_solve.c)
add_executable(game_sdl main.c game_sdl.c)


target_link_libraries(game_test_cchafi game)
target_link_libraries(game_test_tkrayem game)
target_link_libraries(game_test_rabdo game)
target_link_libraries(game_test_v2 game)
target_link_libraries(game_text game)
target_link_libraries(test_queue queue)
target_link_libraries(game_test_tools game)  
target_link_libraries(game queue)
target_link_libraries(game_random game)
target_link_libraries(game_solve game) 
target_link_libraries(game_sdl game ${SDL2_ALL_LIBS} m)




add_test(test_tkrayem_dummy ./game_test_tkrayem dummy)
add_test(test_rabdo_dummy ./game_test_rabdo dummy)
add_test(test_cchafi_dummy ./game_test_cchafi dummy)

add_test(test_tkrayem_set_piece_shape ./game_test_tkrayem set_piece_shape)
add_test(test_tkrayem_set_piece_orientation ./game_test_tkrayem set_piece_orientation)
add_test(test_tkrayem_play_move ./game_test_tkrayem play_move)
add_test(test_tkrayem_is_well_paired ./game_test_tkrayem is_well_paired)
add_test(test_tkrayem_is_connected ./game_test_tkrayem is_connected)
add_test(test_tkrayem_copy ./game_test_tkrayem copy)

add_test(test_rabdo_new_empty ./game_test_rabdo new_empty)
add_test(test_rabdo_new ./game_test_rabdo new)
add_test(test_rabdo_delete ./game_test_rabdo delete)
add_test(test_rabdo_equal ./game_test_rabdo equal)
add_test(test_rabdo_won ./game_test_rabdo won)
add_test(test_rabdo_shuffle_orientation ./game_test_rabdo shuffle_orientation)
add_test(test_rabdo_get_piece_orientation ./game_test_rabdo get_piece_orientation)

add_test(test_cchafi_get_piece_shape ./game_test_cchafi get_piece_shape)
add_test(test_cchafi_reset_orientation ./game_test_cchafi reset_orientation)
add_test(test_cchafi_check_edge ./game_test_cchafi check_edge)
add_test(test_cchafi_print ./game_test_cchafi print)
add_test(test_cchafi_default_game ./game_test_cchafi game_default)
add_test(test_cchafi_default_solution ./game_test_cchafi default_solution)
add_test(test_cchafi_get_ajacent_square ./game_test_cchafi get_ajacent_square)
add_test(test_cchafi_has_half_edge ./game_test_cchafi has_half_edge)

add_test(test_v2_new_empty_ext ./game_test_v2 new_empty_ext)
add_test(test_v2_new_ext ./game_test_v2 new_ext)
add_test(test_v2_redo ./game_test_v2 redo)
add_test(test_v2_undo ./game_test_v2 undo)
add_test(test_v2_nb_rows ./game_test_v2 nb_rows)
add_test(test_v2_nb_cols ./game_test_v2 nb_cols)
add_test(test_v2_is_wrapping ./game_test_v2 is_wrapping)

add_test(test_queue_new_free ./test_queue new_free)
add_test(test_queue_push_head ./test_queue push_head)
add_test(test_queue_pop_head ./test_queue pop_head)
add_test(test_queue_push_tail ./test_queue push_tail)
add_test(test_queue_pop_tail ./test_queue pop_tail)
add_test(test_queue_length ./test_queue length)
add_test(test_queue_empty ./test_queue empty)
add_test(test_queue_clear ./test_queue clear)

add_test(test_tools_game_load ./game_test_tools load)
add_test(test_tools_game_save ./game_test_tools save)
add_test(test_tools_game_solve ./game_test_tools solve)
add_test(test_tools_game_nb_solutions ./game_test_tools nb_solutions)

# Copier les fichiers de jeu dans le dossier de build
file(COPY ${CMAKE_CURRENT_SOURCE_DIR}/default.txt DESTINATION ${CMAKE_CURRENT_BINARY_DIR})
file(COPY ${CMAKE_CURRENT_SOURCE_DIR}/default.sol DESTINATION ${CMAKE_CURRENT_BINARY_DIR})
file(COPY ${CMAKE_CURRENT_SOURCE_DIR}/game11.txt DESTINATION ${CMAKE_CURRENT_BINARY_DIR})
file(COPY ${CMAKE_CURRENT_SOURCE_DIR}/game11.sol1 DESTINATION ${CMAKE_CURRENT_BINARY_DIR})
file(COPY ${CMAKE_CURRENT_SOURCE_DIR}/game11.sol2 DESTINATION ${CMAKE_CURRENT_BINARY_DIR})
file(COPY res DESTINATION ${CMAKE_CURRENT_BINARY_DIR})

