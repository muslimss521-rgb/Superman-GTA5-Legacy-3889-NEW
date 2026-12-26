cmake_minimum_required(VERSION 3.21)
project(SupermanGTA5Legacy VERSION 0.1.0 LANGUAGES CXX)

if(NOT WIN32)
  message(FATAL_ERROR "Superman GTA 5 Legacy currently targets Windows x64.")
endif()
if(NOT CMAKE_SIZEOF_VOID_P EQUAL 8)
  message(FATAL_ERROR "Configure this project for x64.")
endif()

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(SCRIPHOOKV_SDK_DIR "" CACHE PATH "Path to the ScriptHookV SDK directory")
find_path(SCRIPHOOKV_INCLUDE_DIR main.h
  HINTS "${SCRIPHOOKV_SDK_DIR}/inc" "${SCRIPHOOKV_SDK_DIR}"
  REQUIRED)
find_library(SCRIPHOOKV_LIBRARY NAMES ScriptHookV
  HINTS "${SCRIPHOOKV_SDK_DIR}/lib" "${SCRIPHOOKV_SDK_DIR}"
  REQUIRED)

add_library(Superman SHARED
  src/core/dllmain.cpp
  src/core/runtime.cpp
  src/config/config.cpp
  src/config/flight_config.cpp
  src/game/game_api.cpp
  src/flight/flight_controller.cpp
  src/effects/flight_effects_controller.cpp
  src/animation/animation_controller.cpp
  src/combat/damage_system.cpp
  src/lasers/heat_vision.cpp
  src/powers/power_system.cpp
  src/audio/audio_system.cpp
  src/ui/hud.cpp
)
target_include_directories(Superman PRIVATE "${SCRIPHOOKV_INCLUDE_DIR}" "${CMAKE_CURRENT_SOURCE_DIR}/src")
target_link_libraries(Superman PRIVATE "${SCRIPHOOKV_LIBRARY}")
target_compile_definitions(Superman PRIVATE WIN32_LEAN_AND_MEAN NOMINMAX)
target_compile_options(Superman PRIVATE /W4 /permissive-)
set_target_properties(Superman PROPERTIES PREFIX "" SUFFIX ".asi")
