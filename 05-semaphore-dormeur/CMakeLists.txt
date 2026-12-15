cmake_minimum_required(VERSION 3.19)
project(ex3-dormeur LANGUAGES CXX)

find_package(Qt6 6.5 REQUIRED COMPONENTS Core)

qt_standard_project_setup()

qt_add_executable(ex3-dormeur
    main.cpp
)

target_link_libraries(ex3-dormeur
    PRIVATE
        Qt::Core
)

install(TARGETS ex3-dormeur
    BUNDLE  DESTINATION .
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
)
