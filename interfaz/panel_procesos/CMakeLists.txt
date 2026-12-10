cmake_minimum_required(VERSION 3.28)
project(Prueba LANGUAGES CXX)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
option(BUILD_SHARED_LIBS "Build shared libraries" ON)

# Necesario para que los acentos del codigo fuente (UTF-8) se lean bien en MSVC
if(MSVC)
    add_compile_options(/utf-8)
endif()

include(FetchContent)
FetchContent_Declare(SFML
    GIT_REPOSITORY https://github.com/SFML/SFML.git
    GIT_TAG 3.0.2
    GIT_SHALLOW ON
    EXCLUDE_FROM_ALL
    SYSTEM)
FetchContent_MakeAvailable(SFML)

# Demo del panel "Procesos" (la parte de esta persona)
add_executable(demo_panel src/demo_panel.cpp)
target_compile_features(demo_panel PRIVATE cxx_std_17)
target_link_libraries(demo_panel PRIVATE SFML::Graphics)

if(WIN32)
    # Copia las DLL de SFML junto al .exe
    add_custom_command(
        TARGET demo_panel POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
            $<TARGET_RUNTIME_DLLS:demo_panel> $<TARGET_FILE_DIR:demo_panel>
        COMMAND_EXPAND_LISTS)
endif()

# Si existe assets/fuente.ttf, se copia junto al .exe
if(EXISTS ${CMAKE_SOURCE_DIR}/assets/fuente.ttf)
    add_custom_command(
        TARGET demo_panel POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
            ${CMAKE_SOURCE_DIR}/assets/fuente.ttf $<TARGET_FILE_DIR:demo_panel>/fuente.ttf)
endif()
