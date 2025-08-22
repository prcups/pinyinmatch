cmake_minimum_required(VERSION 3.16)

project(pinyinmatch VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTORCC ON)

# Find the Qt Widgets library
find_package(Qt6 REQUIRED COMPONENTS Widgets)

qt_standard_project_setup()

qt_add_executable(pinyinmatch
    test.cpp
    pinyinmatch.cpp
    res.qrc
)

# Use the Widgets module from Qt 6.
target_link_libraries(pinyinmatch PRIVATE Qt6::Widgets)

# Install the executable
install(TARGETS pinyinmatch DESTINATION bin)

