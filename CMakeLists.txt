cmake_minimum_required(VERSION 3.5)

project(Log-GUI VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_INCLUDE_CURRENT_DIR ON)

set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(QT NAMES Qt5 REQUIRED COMPONENTS Widgets Concurrent)
find_package(Qt5 REQUIRED COMPONENTS Widgets Concurrent)

file(GLOB_RECURSE proj_sources "src/*.hpp" "src/*.h" "src/*.cpp" "src/*.ui")
set(PROJECT_SOURCES ${proj_sources})

add_executable(${PROJECT_NAME} ${proj_sources})
add_compile_definitions(PROJECT_NAME_STRING="${PROJECT_NAME}")
target_link_libraries(${PROJECT_NAME} PRIVATE Qt5::Widgets Qt5::Concurrent)
