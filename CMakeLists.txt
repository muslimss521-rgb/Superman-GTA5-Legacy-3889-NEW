cmake_minimum_required(VERSION 3.16)
project(SuperHeroV CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(NOT MSVC)
    message(FATAL_ERROR "Собирайте в Visual Studio (MSVC), x64.")
endif()

set(SHV_SDK_DIR "${CMAKE_SOURCE_DIR}/sdk" CACHE PATH "Путь к ScriptHookV SDK")
if(NOT EXISTS "${SHV_SDK_DIR}/inc/main.h" OR NOT EXISTS "${SHV_SDK_DIR}/lib/ScriptHookV.lib")
    message(FATAL_ERROR "Не найден ScriptHookV SDK. Скачайте его и распакуйте inc/ и lib/ в ${SHV_SDK_DIR} (см. sdk/README.md).")
endif()

add_library(SuperHeroV SHARED
    src/main.cpp
    src/script.cpp
    src/config.cpp
)

target_include_directories(SuperHeroV PRIVATE "${SHV_SDK_DIR}/inc")
target_link_libraries(SuperHeroV PRIVATE "${SHV_SDK_DIR}/lib/ScriptHookV.lib")
target_compile_definitions(SuperHeroV PRIVATE NOMINMAX WIN32_LEAN_AND_MEAN _CRT_SECURE_NO_WARNINGS)
target_compile_options(SuperHeroV PRIVATE /utf-8 /W3 /permissive)

# Статический рантайм — не нужен VC++ Redistributable
set_property(TARGET SuperHeroV PROPERTY MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")

# На выходе SuperHeroV.asi
set_target_properties(SuperHeroV PROPERTIES PREFIX "" SUFFIX ".asi")

add_custom_command(TARGET SuperHeroV POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
            "${CMAKE_SOURCE_DIR}/SuperHeroV.ini" "$<TARGET_FILE_DIR:SuperHeroV>/SuperHeroV.ini")
