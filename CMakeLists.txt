cmake_minimum_required(VERSION 3.14)
project(3DViewerPrototype LANGUAGES CXX)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets OpenGL OpenGLWidgets)
find_package(OpenGL REQUIRED)

set(APP_SOURCES
    main.cpp
    view/qt_view.cpp
    view/gl_view.cpp
    view/control_panel.cpp
    view/spinbox_ui.cpp
    controller/controller.cpp        
    model/model.cpp 
    model/backend.cpp 
    model/settings_handler.cpp
    settings/settings.cpp 
)

set(APP_HEADERS
    includes/view/qt_view.h
    includes/adapters.h
    includes/controller/controller.h
    includes/model/backend.hpp
    includes/model/model.h
    includes/model/settings_handler.h
    includes/settings.h
    includes/transform_types.h
)

add_executable(${PROJECT_NAME}
    ${APP_SOURCES}
    ${APP_HEADERS}
)

target_include_directories(${PROJECT_NAME}
    PRIVATE ${CMAKE_SOURCE_DIR}/includes
)

target_link_libraries(${PROJECT_NAME}
    PRIVATE
        Qt6::Widgets
        Qt6::OpenGL
        Qt6::OpenGLWidgets
        OpenGL::GL
)

include(FetchContent)
FetchContent_Declare(
  googletest
  URL https://github.com/google/googletest/archive/refs/heads/main.zip
)
set(INSTALL_GTEST OFF)
set(BUILD_GMOCK OFF)
FetchContent_MakeAvailable(googletest)
enable_testing()

set(TEST_SOURCES
    tests/backend_tests.cpp
    model/model.cpp
    model/backend.cpp
    model/settings_handler.cpp
    settings/settings.cpp
)

add_executable(BackendTests
    ${TEST_SOURCES}
)

target_include_directories(BackendTests
    PRIVATE ${CMAKE_SOURCE_DIR}/includes
)

target_link_libraries(BackendTests
    PRIVATE
        gtest
        gtest_main
        Qt6::Widgets
        Qt6::OpenGL
        Qt6::OpenGLWidgets
        OpenGL::GL
)