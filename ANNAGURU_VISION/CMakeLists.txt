cmake_minimum_required(VERSION 3.20)
project(ANNAGURU_VISION)

set(CMAKE_CXX_STANDARD 17)

# 1. FORCE CLion to look in the Homebrew folder
set(OpenCV_DIR "/opt/homebrew/lib/cmake/opencv4")

# 2. Find the package
find_package(OpenCV REQUIRED)

# 3. Standard Setup
include_directories(${OpenCV_INCLUDE_DIRS})
add_executable(ANNAGURU_VISION main.cpp)
target_link_libraries(ANNAGURU_VISION ${OpenCV_LIBS})