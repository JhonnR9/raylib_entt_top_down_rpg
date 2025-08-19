
project(.)

add_executable(texture_packer
        src/texture_packer.cpp
)

target_include_directories(texture_packer PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/src
)

target_link_libraries(texture_packer PRIVATE nlohmann stb_image)
target_compile_definitions(texture_packer PRIVATE RESOURCE_PATH=\"${CMAKE_SOURCE_DIR}/game/resources\")