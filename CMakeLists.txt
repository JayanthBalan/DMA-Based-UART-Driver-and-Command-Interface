# Set the minimum version of CMake that can be used
cmake_minimum_required(VERSION 3.20)

# Enable compile command to ease indexing with e.g. clangd
set(CMAKE_EXPORT_COMPILE_COMMANDS TRUE)
set(CMAKE_C_COMPILER_FORCED TRUE)
set(CMAKE_CXX_COMPILER_FORCED TRUE)

# Set target definition variables required by the toolchain file
include(${CMAKE_CURRENT_SOURCE_DIR}/cmake/target.cmake)

# Set the toolchain file for cross-compilation
include(${CMAKE_CURRENT_SOURCE_DIR}/cmake/gcc-arm-none-eabi.cmake)

# Project definition
project(Project-Blackthorn)

# Enable CMake support for ASM and C/CPP languages
enable_language(C CXX ASM)

set(PROJECT_NAME Project-Blackthorn)

# Create an executable object type
add_executable(${PROJECT_NAME})

# Include additional CMake files for flags, components, and files
include(${CMAKE_CURRENT_SOURCE_DIR}/cmake/flags.cmake)
include(${CMAKE_CURRENT_SOURCE_DIR}/cmake/components.cmake)
include(${CMAKE_CURRENT_SOURCE_DIR}/cmake/files.cmake)

# Add sources to executable/library
target_sources(${PROJECT_NAME} PRIVATE
  # User defined sources
)

# Add include directories
target_include_directories(${PROJECT_NAME} PRIVATE
  # User defined include directories
)

add_subdirectory(lib/systick-ops-dd)
add_subdirectory(lib/uart-sm-ops-dd)
add_subdirectory(lib/dma-uart2-sm-ops-dd)
add_subdirectory(lib/profiler-ops)

set(PROJECT_INC_DIR "${CMAKE_CURRENT_SOURCE_DIR}/Inc")
target_include_directories(systick-ops PRIVATE ${PROJECT_INC_DIR})
target_include_directories(serial-pc-ops PRIVATE ${PROJECT_INC_DIR})
target_include_directories(dma-uart2-sm-ops PRIVATE ${PROJECT_INC_DIR})
target_include_directories(profiler-ops PRIVATE ${PROJECT_INC_DIR})

# Compiler options
target_compile_options(systick-ops PRIVATE -mcpu=cortex-m4 -mfpu=fpv4-sp-d16 -mfloat-abi=hard -mthumb)
target_compile_options(serial-pc-ops PRIVATE -mcpu=cortex-m4 -mfpu=fpv4-sp-d16 -mfloat-abi=hard -mthumb)
target_compile_options(dma-uart2-sm-ops PRIVATE -mcpu=cortex-m4 -mfpu=fpv4-sp-d16 -mfloat-abi=hard -mthumb)
target_compile_options(profiler-ops PRIVATE -mcpu=cortex-m4 -mfpu=fpv4-sp-d16 -mfloat-abi=hard -mthumb)

set(FTAF_STAT_MAX_CNT 32 CACHE STRING "Maximum profiler entries")

# Add additional defined symbols
target_compile_definitions(profiler-ops PRIVATE
  # Add additional defined symbols here
  FTAF_STAT_MAX_CNT=${FTAF_STAT_MAX_CNT}
)

# Linker options
target_link_options(${PROJECT_NAME} PRIVATE 
  # User defined linker options
  -finstrument-functions
)

# Add additional linker search directories
target_link_directories(${PROJECT_NAME} PRIVATE
  # Add additional linker search directories here
)

# Add additional linker libraries
target_link_libraries(${PROJECT_NAME} PRIVATE
  # Add additional linker libraries here
  systick-ops
  profiler-ops
)

target_link_libraries(profiler-ops PRIVATE
  serial-pc-ops
  dma-uart2-sm-ops
)
