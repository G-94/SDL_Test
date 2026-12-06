cmake_minimum_required(VERSION 3.20)
project(MySDL3Project C)

set(SDL3_DIR "${CMAKE_CURRENT_SOURCE_DIR}/SDL3_VS/cmake")

find_package(SDL3 REQUIRED CONFIG COMPONENTS SDL3-shared)

add_executable(MyGame WIN32 main.c)

target_link_libraries(MyGame PRIVATE SDL3::SDL3)

if(WIN32)
    add_custom_command(TARGET MyGame POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
            "$<TARGET_FILE:SDL3::SDL3-shared>"
            "$<TARGET_FILE_DIR:MyGame>"
    )
endif()