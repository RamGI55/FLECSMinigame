# CMakeList.txt : CMake project for FLECSMiniGames, include source and define
# project specific logic here.
#
cmake_minimum_required (VERSION 3.10)

# Enable Hot Reload for MSVC compilers if supported.
if (POLICY CMP0141)
  cmake_policy(SET CMP0141 NEW)
  set(CMAKE_MSVC_DEBUG_INFORMATION_FORMAT "$<IF:$<AND:$<C_COMPILER_ID:MSVC>,$<CXX_COMPILER_ID:MSVC>>,$<$<CONFIG:Debug,RelWithDebInfo>:EditAndContinue>,$<$<CONFIG:Debug,RelWithDebInfo>:ProgramDatabase>>")
endif()

project ("FLECSMiniGames")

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
    GIT_TAG master
)
 
# Add source to this project's executable.
add_executable (FLECSMiniGames "main.cpp" "Components.h")

# Using C++ 20 Substituted Legacy global setting
target_compile_features(FLECSMiniGames PRIVATE cxx_std_20)
FetchContent_MakeAvailable(flecs)
FetchContent_MakeAvailable(SDL3) 
target_link_libraries(FLECSMiniGames PRIVATE flecs::flecs_static)
target_link_libraries(FLECSMiniGames PRIVATE SDL3::SDL3)

if (CMAKE_VERSION VERSION_GREATER 3.12)
  set_property(TARGET FLECSMiniGames PROPERTY CXX_STANDARD 20)
endif()

# TODO: Add tests and install targets if needed.
