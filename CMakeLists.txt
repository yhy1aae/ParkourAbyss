cmake_minimum_required(VERSION 3.24)
project(ParkourAbyss LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# ---------------------------------------------------------------------------
# raylib
# Downloaded from GitHub the first time the project is configured, so every
# teammate builds against the same version (6.2) with nothing extra to install.
# To build offline from the copy the raylib Windows installer puts on your PC,
# add this CMake option:  -DFETCHCONTENT_SOURCE_DIR_RAYLIB=C:/raylib/raylib
# ---------------------------------------------------------------------------
include(FetchContent)
set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
FetchContent_Declare(
    raylib
    URL https://github.com/raysan5/raylib/archive/refs/tags/6.2.tar.gz
    DOWNLOAD_EXTRACT_TIMESTAMP TRUE
)
FetchContent_MakeAvailable(raylib)

# ---------------------------------------------------------------------------
# The game
# ---------------------------------------------------------------------------
add_executable(ParkourAbyss
    src/main.cpp
    src/game.cpp
    src/player.cpp
    src/level.cpp
    src/enemy.cpp
)
target_link_libraries(ParkourAbyss PRIVATE raylib)

if (CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(ParkourAbyss PRIVATE -Wall)
endif()

# MinGW (CLion's default compiler on Windows): put everything inside the .exe,
# so it also runs when you double-click it outside the IDE.
if (MINGW)
    target_link_options(ParkourAbyss PRIVATE -static)
endif()
