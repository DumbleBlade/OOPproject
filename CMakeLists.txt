cmake_minimum_required(VERSION 3.14)
project(MechanicsEngine VERSION 1.0 LANGUAGES CXX)

if(NOT WIN32 AND NOT (UNIX AND NOT APPLE))
    message(FATAL_ERROR "This project only supports Linux and Windows.")
endif()

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include(FetchContent)

get_filename_component(RAYLIB_DIR "${CMAKE_CURRENT_SOURCE_DIR}/../raylib" ABSOLUTE)

add_executable(${PROJECT_NAME}
    main.cpp
    PhyEng.cpp
    shapes.cpp
    vec.cpp
)

target_include_directories(${PROJECT_NAME} PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}")

find_library(RAYLIB_STATIC_LIB
    NAMES raylib libraylib.a
    HINTS
        "${RAYLIB_DIR}/src"
        "${RAYLIB_DIR}/lib"
        "${RAYLIB_DIR}/build/raylib"
        /usr/local/lib
    NO_DEFAULT_PATH
)

if(RAYLIB_STATIC_LIB)
    message(STATUS "Using prebuilt raylib: ${RAYLIB_STATIC_LIB}")
    target_include_directories(${PROJECT_NAME} PRIVATE
        "${RAYLIB_DIR}/src"
        "${RAYLIB_DIR}/include"
    )
    target_link_libraries(${PROJECT_NAME} PRIVATE "${RAYLIB_STATIC_LIB}")
elseif(EXISTS "${RAYLIB_DIR}/CMakeLists.txt")
    message(STATUS "Building local raylib from source: ${RAYLIB_DIR}")
    set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
    set(BUILD_GAMES    OFF CACHE BOOL "" FORCE)
    add_subdirectory("${RAYLIB_DIR}" "${CMAKE_BINARY_DIR}/raylib")
    target_include_directories(${PROJECT_NAME} PRIVATE "${RAYLIB_DIR}/src")
    target_link_libraries(${PROJECT_NAME} PRIVATE raylib)
else()
    find_package(raylib QUIET)
    if(raylib_FOUND)
        message(STATUS "Using system-installed raylib")
        target_link_libraries(${PROJECT_NAME} PRIVATE raylib)
    else()
        message(STATUS "raylib not found locally, fetching from GitHub...")
        FetchContent_Declare(
            raylib
            GIT_REPOSITORY https://github.com/raysan5/raylib.git
            GIT_TAG        5.5
            GIT_SHALLOW    TRUE
        )
        set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
        set(BUILD_GAMES    OFF CACHE BOOL "" FORCE)
        FetchContent_MakeAvailable(raylib)
        target_link_libraries(${PROJECT_NAME} PRIVATE raylib)
    endif()
endif()

find_path(RAYLIB_CPP_INC
    NAMES raylib-cpp.hpp
    HINTS
        "${RAYLIB_DIR}/src"
        "${RAYLIB_DIR}/include"
        "${CMAKE_CURRENT_SOURCE_DIR}/../raylib-cpp/include"
        /usr/local/include
        /usr/include
)

if(RAYLIB_CPP_INC)
    message(STATUS "Using local raylib-cpp: ${RAYLIB_CPP_INC}")
    target_include_directories(${PROJECT_NAME} PRIVATE "${RAYLIB_CPP_INC}")
else()
    message(STATUS "raylib-cpp not found locally, fetching from GitHub...")
    FetchContent_Declare(
        raylib_cpp
        GIT_REPOSITORY https://github.com/RobLoach/raylib-cpp.git
        GIT_TAG        v5.5.0
        GIT_SHALLOW    TRUE
    )
    set(BUILD_RAYLIB_CPP_EXAMPLES OFF CACHE BOOL "" FORCE)
    FetchContent_MakeAvailable(raylib_cpp)
    target_link_libraries(${PROJECT_NAME} PRIVATE raylib_cpp)
endif()

if(WIN32)
    target_link_libraries(${PROJECT_NAME} PRIVATE winmm gdi32 opengl32)
elseif(UNIX AND NOT APPLE)
    target_link_libraries(${PROJECT_NAME} PRIVATE m dl pthread X11)
endif()
