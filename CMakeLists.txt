cmake_minimum_required(VERSION 3.16)

project(test_effective LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(test_effective
    src/main.cpp
    src/input/text_parser.cpp
    src/core/list_builder.cpp
    src/codec/binary_serializer.cpp
    src/utils/list_utils.cpp
)

target_include_directories(test_effective PRIVATE src)

if(MSVC)
    target_compile_options(test_effective PRIVATE /W4 /permissive-)
else()
    target_compile_options(test_effective PRIVATE -Wall -Wextra -Wpedantic)
endif()
