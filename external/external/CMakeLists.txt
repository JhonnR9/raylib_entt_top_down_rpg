cmake_minimum_required(VERSION 3.31)
project(fast_engine)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Output binário
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

# Adiciona subdiretórios
add_subdirectory(external)
add_subdirectory(engine)
add_subdirectory(game)
add_subdirectory(tools/texture_packer)
