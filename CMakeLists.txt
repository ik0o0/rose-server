cmake_minimum_required(VERSION 3.20)
project(RoseServer LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_executable(rose_server
	src/main.cpp
)

target_include_directories(rose_server
    PRIVATE
		${PROJECT_SOURCE_DIR}/include
)

include(FetchContent)

set(PISTACHE_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(PISTACHE_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(PISTACHE_BUILD_DOCS OFF CACHE BOOL "" FORCE)

FetchContent_Declare(
	pistacheio
	GIT_REPOSITORY https://github.com/pistacheio/pistache.git
	GIT_TAG v0.4.26
)
FetchContent_MakeAvailable(pistacheio)

add_library(pistacheio INTERFACE)
target_include_directories(pistacheio INTERFACE
	${pistacheio_SOURCE_DIR}/include
)

target_link_libraries(rose_server PRIVATE pistacheio)

if (MSVC)
	target_compile_options(rose_server PRIVATE /W4 /permissive-)
else()
	target_compile_options(rose_server PRIVATE -Wall -Wextra -Wpedantic)
endif()
