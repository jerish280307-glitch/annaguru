cmake_minimum_required(VERSION 3.27)
project(ANNAGURU_AI)

set(CMAKE_CXX_STANDARD 17)

find_package(OpenCV REQUIRED)
include_directories(${OpenCV_INCLUDE_DIRS})

add_executable(ANNAGURU_AI main.cpp)

target_link_libraries(ANNAGURU_AI ${OpenCV_LIBS})