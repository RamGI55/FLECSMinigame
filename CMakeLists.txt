# CMakeList.txt : CMake project for FLECSMiniGames, include source and define
# project specific logic here.
#
cmake_minimum_required (VERSION 3.21)

# Enable Hot Reload for MSVC compilers if supported.
if (POLICY CMP0141)
  cmake_policy(SET CMP0141 NEW)
  set(CMAKE_MSVC_DEBUG_INFORMATION_FORMAT "$<IF:$<AND:$<C_COMPILER_ID:MSVC>,$<CXX_COMPILER_ID:MSVC>>,$<$<CONFIG:Debug,RelWithDebInfo>:EditAndContinue>,$<$<CONFIG:Debug,RelWithDebInfo>:ProgramDatabase>>")
endif()

project ("FLECSMiniGames")

# Emit compile_commands.json so clangd (nvim LSP) can find FetchContent headers
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Fetching Libraries
include(FetchContent)

FetchContent_Declare(
    SDL3 
    GIT_REPOSITORY https://github.com/libsdl-org/SDL.git
    GIT_TAG release-3.2.0
) 

FetchContent_Declare(
    flecs
    GIT_REPOSITORY https://github.com/SanderMertens/flecs.git
    GIT_TAG v4.2.0
    GIT_SHALLOW TRUE
)
# Add source to this project's executable.
add_executable (FLECSMiniGames "main.cpp" "Components.h"
        Grid.h
        Helper.h
        InputSystem.h
        GameSystem.h
        TetrominoSystem.h
)

# Using C++ 20 Substituted Legacy global setting
target_compile_features(FLECSMiniGames PRIVATE cxx_std_20)
FetchContent_MakeAvailable(flecs)
FetchContent_MakeAvailable(SDL3) 
target_link_libraries(FLECSMiniGames PRIVATE flecs::flecs_static)
target_link_libraries(FLECSMiniGames PRIVATE SDL3::SDL3)

# Copy runtime DLLs (SDL3.dll) next to the executable so it can launch
add_custom_command(TARGET FLECSMiniGames POST_BUILD
  COMMAND ${CMAKE_COMMAND} -E copy_if_different $<TARGET_RUNTIME_DLLS:FLECSMiniGames> $<TARGET_FILE_DIR:FLECSMiniGames>
  COMMAND_EXPAND_LISTS
)

if (CMAKE_VERSION VERSION_GREATER 3.12)
  set_property(TARGET FLECSMiniGames PROPERTY CXX_STANDARD 20)
endif()

# TODO: Add tests and install targets if needed.
