cmake_minimum_required(VERSION 3.20)
project(AbyssLegion LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(legion_core STATIC
    src/robot.cpp
    src/enemy.cpp
    src/army_manager.cpp
    src/battle.cpp
    src/stages.cpp
)

target_include_directories(legion_core PUBLIC include)

add_executable(legion src/main.cpp)
target_link_libraries(legion PRIVATE legion_core)

if(TARGET legion)
  set_target_properties(legion PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}"
  )
endif()
