cmake_minimum_required(VERSION 3.28)
project(Commune LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)   # helps clangd / VS Code IntelliSense

# Put the executable in build/bin so it can find the assets folder copied next to it
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

# --- SFML: downloaded and built automatically, no manual install needed ---
include(FetchContent)
FetchContent_Declare(SFML
    GIT_REPOSITORY https://github.com/SFML/SFML.git
    GIT_TAG 3.1.0
    GIT_SHALLOW ON
    EXCLUDE_FROM_ALL
    SYSTEM)
set(SFML_BUILD_NETWORK OFF CACHE BOOL "" FORCE)
set(BUILD_SHARED_LIBS OFF CACHE BOOL "" FORCE)  # static SFML: no DLLs to copy around on Windows
FetchContent_MakeAvailable(SFML)

# --- The game ---
file(GLOB_RECURSE GAME_SOURCES CONFIGURE_DEPENDS src/*.cpp)
add_executable(commune ${GAME_SOURCES})
target_include_directories(commune PRIVATE src)
target_link_libraries(commune PRIVATE SFML::Graphics SFML::Audio)

if(MSVC)
    target_compile_options(commune PRIVATE /W4)
else()
    target_compile_options(commune PRIVATE -Wall -Wextra -Wpedantic)
endif()

# Copy assets/ next to the executable after every build
add_custom_command(TARGET commune POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
            ${CMAKE_SOURCE_DIR}/assets $<TARGET_FILE_DIR:commune>/assets)
