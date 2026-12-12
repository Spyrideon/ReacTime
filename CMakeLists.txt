cmake_minimum_required(VERSION 3.24)
project(ReacTime LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Put the executable straight into the build folder (e.g. cmake-build-debug/),
# so it sits next to the copied assets folder.
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR})

# ---- SFML (downloaded and built by CMake, linked statically) ----
include(FetchContent)
set(BUILD_SHARED_LIBS OFF CACHE BOOL "" FORCE)
set(SFML_BUILD_AUDIO OFF CACHE BOOL "" FORCE)
set(SFML_BUILD_NETWORK OFF CACHE BOOL "" FORCE)
FetchContent_Declare(SFML
    GIT_REPOSITORY https://github.com/SFML/SFML.git
    GIT_TAG 3.0.2
    GIT_SHALLOW ON
    EXCLUDE_FROM_ALL
    SYSTEM)
FetchContent_MakeAvailable(SFML)

# ---- ReacTime ----
add_executable(ReacTime
    ReacTime/main.cpp
    ReacTime/ApplicationManager.cpp
    ReacTime/Assets.cpp
    ReacTime/Checkbox.cpp
    ReacTime/Slider.cpp
    ReacTime/TestMenu.cpp
    ReacTime/Button.cpp
    ReacTime/GraphScreen.cpp
    ReacTime/ReacTScreen.cpp
    ReacTime/Screen.cpp)

target_link_libraries(ReacTime PRIVATE SFML::Graphics)

# Copy assets/ next to the executable after every build
add_custom_command(TARGET ReacTime POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
            ${CMAKE_SOURCE_DIR}/assets $<TARGET_FILE_DIR:ReacTime>/assets
    COMMENT "Copying assets next to the executable")
