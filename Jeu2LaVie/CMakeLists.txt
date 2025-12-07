cmake_minimum_required(VERSION 3.10)
project(Jeu2LaVie CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Include project headers (including bundled SFML headers in include/SFML)
include_directories(${CMAKE_SOURCE_DIR}/include)

option(BUILD_UI "Build UI/Lobby and graphical frontend" ON)

# Collect sources (by default include all .cpp in src)
file(GLOB_RECURSE SRC_FILES ${CMAKE_SOURCE_DIR}/src/*.cpp)

# Exclude internal console-only launcher now that runConway is merged into Jeu.cpp
list(REMOVE_ITEM SRC_FILES ${CMAKE_SOURCE_DIR}/src/ConwayCoreLauncher.cpp)

# If UI is disabled, remove known UI source files to avoid accidentally
# compiling Lobby/Buttons/graphics code when you only want the core.
if(NOT BUILD_UI)
    list(REMOVE_ITEM SRC_FILES
        ${CMAKE_SOURCE_DIR}/src/Lobby.cpp
        ${CMAKE_SOURCE_DIR}/src/Bouton.cpp
        # Keep ConwayLauncher.cpp for console/core mode (it provides runConway)
        # ${CMAKE_SOURCE_DIR}/src/ConwayLauncher.cpp
        ${CMAKE_SOURCE_DIR}/src/main.cpp # we'll provide a minimal main in core if needed
    )
    # Explicitly set core sources (safe fallback) if the glob left too much out
    set(CORE_SOURCES
        ${CMAKE_SOURCE_DIR}/src/Jeu.cpp
        ${CMAKE_SOURCE_DIR}/src/Grille.cpp
        ${CMAKE_SOURCE_DIR}/src/Cellule.cpp
        ${CMAKE_SOURCE_DIR}/src/Regle.cpp
        ${CMAKE_SOURCE_DIR}/src/winwrapper.cpp
    )
    # If a local main.cpp exists for core, include it
    if(EXISTS ${CMAKE_SOURCE_DIR}/src/main.cpp)
        list(APPEND CORE_SOURCES ${CMAKE_SOURCE_DIR}/src/main.cpp)
    endif()
    set(SRC_FILES ${CORE_SOURCES})
endif()

# Le dossier src/ contient toute l'implémentation active.

add_executable(Jeu2LaVie ${SRC_FILES})

# Place les exécutables et bibliothèques générés dans le dossier `bin/`
set_target_properties(Jeu2LaVie PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}/bin
    ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}/bin
    LIBRARY_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}/bin
)

# Link static libs from lib/ if present
file(GLOB LIB_FILES ${CMAKE_SOURCE_DIR}/lib/*.a)
if(LIB_FILES)
    message(STATUS "Linking static libs: ${LIB_FILES}")
    target_link_libraries(Jeu2LaVie PRIVATE ${LIB_FILES})
endif()

# On Windows, link ws2_32 if network used by SFML
if(WIN32)
    target_link_libraries(Jeu2LaVie PRIVATE ws2_32)
endif()

# Compiler warnings
if(MSVC)
    target_compile_options(Jeu2LaVie PRIVATE /W4 /permissive-)
else()
    target_compile_options(Jeu2LaVie PRIVATE -Wall -Wextra -Wpedantic)
endif()
