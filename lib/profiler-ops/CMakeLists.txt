
add_library(profiler-ops STATIC profiler-ops.c)
target_include_directories(profiler-ops PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
