cmake_minimum_required(VERSION 3.16.0)
project(detect)

set(CMAKE_CXX_STANDARD 11)

find_package( OpenCV REQUIRED )
include_directories( ${OpenCV_INCLUDE_DIRS} )

file(GLOB SRC_FILES *.cpp)
add_executable(${CMAKE_PROJECT_NAME} ${SRC_FILES})

#add_library(${CMAKE_PROJECT_NAME} SHARED court_detect_wrapper.cpp CourtLinePixelDetector.cpp GlobalParameters.cpp DebugHelpers.cpp TimeMeasurement.cpp Line.cpp geometry.cpp)

target_link_libraries( ${CMAKE_PROJECT_NAME} ${OpenCV_LIBS} )
