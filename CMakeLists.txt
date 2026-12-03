cmake_minimum_required(VERSION 3.20)
project(LibrarySystem LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

file(GLOB SOURCES CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp")

add_executable(LibrarySystem ${SOURCES})
target_include_directories(LibrarySystem PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/src")

if (MSVC)
    target_compile_options(LibrarySystem PRIVATE /utf-8 /W3)
else()
    target_compile_options(LibrarySystem PRIVATE -Wall -Wextra)
    target_link_options(LibrarySystem PRIVATE -static)
endif()

# 让 exe 输出到项目根下的 bin 目录，data 目录也在项目根，方便直接双击运行。
set_target_properties(LibrarySystem PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/bin")
