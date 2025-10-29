cmake_minimum_required(VERSION 3.28)
project(soccer_2d VERSION 0.1 LANGUAGES CXX)

set(BUILD_SHARED_LIBS ON CACHE BOOL "Build shared libraries" FORCE)

add_subdirectory(thirdparty/SFML)

add_executable(${PROJECT_NAME})

target_sources(${PROJECT_NAME} PRIVATE
    src/main.cxx
)

target_sources(${PROJECT_NAME} PRIVATE
    FILE_SET CXX_MODULES
    BASE_DIRS src
    FILES
        src/game.cxx
        src/game_application.cxx
        src/soccer_field.cxx
        src/rectangle_collision.cxx
        src/ball.cxx
)

target_compile_features(${PROJECT_NAME} PRIVATE cxx_std_23)

target_link_libraries(${PROJECT_NAME} PRIVATE
    sfml-graphics
    sfml-window
    sfml-system
)

if(CMAKE_BUILD_TYPE STREQUAL "Debug")
    target_compile_definitions(${PROJECT_NAME} PRIVATE DEBUG_ENABLED)
endif()
