cmake_minimum_required(VERSION 3.16.0)
project(detect)

set(CMAKE_CXX_STANDARD 11)

find_package( OpenCV REQUIRED )
include_directories( ${OpenCV_INCLUDE_DIRS} )
include_directories( ${CMAKE_CURRENT_SOURCE_DIR}/include )

file(GLOB SRC_FILES src/*.cpp)
add_executable(${CMAKE_PROJECT_NAME}
    app/main.cpp
    bindings/court_detect_wrapper.cpp
    ${SRC_FILES}
)

target_link_libraries( ${CMAKE_PROJECT_NAME} ${OpenCV_LIBS} )
