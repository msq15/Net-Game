cmake_minimum_required(VERSION 3.5)
project(game_text C)

include(CTest)
enable_testing()

set(CMAKE_C_FLAGS "-std=c99 -g -Wall --coverage")

include(sdl2.cmake)
message(STATUS "SDL2 include dir: ${SDL2_ALL_INC}")
message(STATUS "SDL2 all libraries: ${SDL2_ALL_LIBS}")

# Headers
include_directories(include)
include_directories(${SDL2_ALL_INC})

# Compilation de la librairie principale
add_library(game STATIC
  src/game.c
  src/game_aux.c
  src/game_ext.c
  src/game_tools.c
  src/game_private.c
  src/queue.c
  src/model.c
  src/model_private.c
)
target_include_directories(game PUBLIC include)

# Exécutables
add_executable(game_text apps/game_text.c)
target_link_libraries(game_text game ${SDL2_ALL_LIBS} m)

add_executable(game_random apps/game_random.c)
target_link_libraries(game_random game ${SDL2_ALL_LIBS} m)

add_executable(game_solve apps/game_solve.c)
target_link_libraries(game_solve game ${SDL2_ALL_LIBS} m)

add_executable(game_sdl apps/game_sdl.c)
target_link_libraries(game_sdl game ${SDL2_ALL_LIBS} m)

## Copie des ressources
file(COPY res DESTINATION ${CMAKE_CURRENT_BINARY_DIR})

# UNIT TESTS
add_executable(test_game_core tests/test_game_core.c)
target_link_libraries(test_game_core game)
add_test(test_core_dummy ./test_game_core dummy)
add_test(test_core_copy ./test_game_core game_copy)
add_test(test_core_equal ./test_game_core game_equal)
add_test(test_core_delete ./test_game_core game_delete)
add_test(test_core_won ./test_game_core game_won)
add_test(test_core_shuffle ./test_game_core game_shuffle_orientation)
add_test(test_core_default ./test_game_core game_default)
add_test(test_core_default_solution ./test_game_core game_default_solution)

add_executable(test_game_ext tests/test_game_ext.c)
target_link_libraries(test_game_ext game)
add_test(test_ext_new_empty ./test_game_ext game_new_empty)
add_test(test_ext_set_shape ./test_game_ext game_set_piece_shape)
add_test(test_ext_set_orient ./test_game_ext game_set_piece_orientation)
add_test(test_ext_get_shape ./test_game_ext game_get_piece_shape)
add_test(test_ext_get_orient ./test_game_ext game_get_piece_orientation)
add_test(test_ext_play_move ./test_game_ext game_play_move)
add_test(test_ext_reset_orient ./test_game_ext game_reset_orientation)
add_test(test_ext_new_ext ./test_game_ext game_new_ext)
add_test(test_ext_new_empty_ext ./test_game_ext game_new_empty_ext)
add_test(test_ext_nb_rows ./test_game_ext game_nb_rows)
add_test(test_ext_nb_cols ./test_game_ext game_nb_cols)
add_test(test_ext_is_wrapping ./test_game_ext game_is_wrapping)
add_test(test_ext_undo ./test_game_ext game_undo)
add_test(test_ext_redo ./test_game_ext game_redo)

add_executable(test_game_tools tests/test_game_tools.c)
target_link_libraries(test_game_tools game)
add_test(test_tools_adjacent ./test_game_tools game_get_ajacent_square)
add_test(test_tools_half_edge ./test_game_tools game_has_half_edge)
add_test(test_tools_check_edge ./test_game_tools game_check_edge)
add_test(test_tools_well_paired ./test_game_tools game_is_well_paired)
add_test(test_tools_connected ./test_game_tools game_is_connected)
add_test(test_tools_print ./test_game_tools game_print)
add_test(test_tools_new ./test_game_tools game_new)
add_test(test_tools_load ./test_game_tools game_load)
add_test(test_tools_save ./test_game_tools game_save)