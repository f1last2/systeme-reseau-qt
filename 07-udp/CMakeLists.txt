cmake_minimum_required(VERSION 3.21)
project(tp1_udp LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 6.5 REQUIRED COMPONENTS Core Network)
qt_standard_project_setup()

qt_add_executable(emetteur emetteur/main.cpp)
target_link_libraries(emetteur PRIVATE Qt6::Core Qt6::Network)

qt_add_executable(recepteur recepteur/main.cpp)
target_link_libraries(recepteur PRIVATE Qt6::Core Qt6::Network)
