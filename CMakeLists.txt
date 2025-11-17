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

FetchContent_Declare(
	asio
	GIT_REPOSITORY https://github.com/chriskohlhoff/asio.git
	GIT_TAG asio-1-36-0
)
FetchContent_MakeAvailable(asio)
target_include_directories(rose_server PRIVATE ${asio_SOURCE_DIR}/asio/include)


set(ASIO_INCLUDE_DIR ${asio_SOURCE_DIR}/asio/include CACHE PATH "Asio include dir")
set(asio_INCLUDE_DIR ${asio_SOURCE_DIR}/asio/include CACHE PATH "Asio include dir")

FetchContent_Declare(
	crow
	GIT_REPOSITORY https://github.com/CrowCpp/Crow.git
	GIT_TAG v1.3.0
)
FetchContent_MakeAvailable(crow)
target_include_directories(rose_server PRIVATE ${crow_SOURCE_DIR}/include)

if (MSVC)
	target_compile_options(rose_server PRIVATE /W4 /permissive-)
else()
	target_compile_options(rose_server PRIVATE -Wall -Wextra -Wpedantic)
endif()
