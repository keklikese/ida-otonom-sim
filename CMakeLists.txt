cmake_minimum_required(VERSION 3.10)
project(IdaOtonomSim)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(spdlog REQUIRED)
find_package(nlohmann_json REQUIRED)
find_package(Threads REQUIRED)

include_directories(include)

file(GLOB SOURCES "src/*.cpp")
add_executable(ida_sim ${SOURCES})

target_compile_definitions(ida_sim PRIVATE SPDLOG_USE_STD_FORMAT)
target_link_libraries(ida_sim PRIVATE spdlog::spdlog_header_only nlohmann_json::nlohmann_json Threads::Threads)
