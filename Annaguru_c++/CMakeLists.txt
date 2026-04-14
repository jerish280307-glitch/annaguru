cmake_minimum_required(VERSION 3.20)
project(Annaguru_c++)

set(CMAKE_CXX_STANDARD 17)

# Find OpenCV
list(APPEND CMAKE_PREFIX_PATH "/opt/homebrew/opt/opencv")
find_package(OpenCV REQUIRED)
include_directories(${OpenCV_INCLUDE_DIRS})

add_executable(Annaguru main.cpp)
target_link_libraries(Annaguru ${OpenCV_LIBS})