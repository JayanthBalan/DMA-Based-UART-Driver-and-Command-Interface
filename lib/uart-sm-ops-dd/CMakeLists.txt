
add_library(serial-pc-ops STATIC serial-pc-ops.c)
target_include_directories(serial-pc-ops PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
