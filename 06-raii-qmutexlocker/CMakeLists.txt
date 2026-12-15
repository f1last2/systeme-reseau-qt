cmake_minimum_required(VERSION 3.19)
project(ex4_raii_mutex1 LANGUAGES CXX)

find_package(Qt6 6.5 REQUIRED COMPONENTS Core)

qt_standard_project_setup()

qt_add_executable(ex4_raii_mutex1
    main.cpp
)

target_link_libraries(ex4_raii_mutex1
    PRIVATE
        Qt::Core
)

install(TARGETS ex4_raii_mutex1
    BUNDLE  DESTINATION .
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
)
