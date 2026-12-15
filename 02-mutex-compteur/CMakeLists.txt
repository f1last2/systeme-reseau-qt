cmake_minimum_required(VERSION 3.19)
project(tp_mutex_semaphore LANGUAGES CXX)

find_package(Qt6 6.5 REQUIRED COMPONENTS Core)

qt_standard_project_setup()

qt_add_executable(tp_mutex_semaphore
    main.cpp
)

target_link_libraries(tp_mutex_semaphore
    PRIVATE
        Qt::Core
)

install(TARGETS tp_mutex_semaphore
    BUNDLE  DESTINATION .
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
)
