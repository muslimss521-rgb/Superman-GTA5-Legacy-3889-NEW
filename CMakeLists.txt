cmake_minimum_required(VERSION 3.16)
project(SuperHeroV CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(NOT MSVC)
    message(FATAL_ERROR "Собирайте в Visual Studio (MSVC), x64.")
endif()

set(SHV_SDK_DIR "${CMAKE_SOURCE_DIR}/sdk" CACHE PATH "Путь к ScriptHookV SDK")

# Поддерживаем обе раскладки: sdk/inc + sdk/lib и все файлы прямо в sdk/
find_path(SHV_INC main.h PATHS "${SHV_SDK_DIR}/inc" "${SHV_SDK_DIR}" NO_DEFAULT_PATH)
find_file(SHV_LIB ScriptHookV.lib PATHS "${SHV_SDK_DIR}/lib" "${SHV_SDK_DIR}" NO_DEFAULT_PATH)
if(NOT SHV_INC OR NOT SHV_LIB)
    message(FATAL_ERROR "Не найден ScriptHookV SDK (main.h и ScriptHookV.lib) в ${SHV_SDK_DIR}. См. sdk/README.md.")
endif()

# Структура исходников повторяет подсистемы Superman ASI.
file(GLOB_RECURSE SHV_SOURCES CONFIGURE_DEPENDS "${CMAKE_SOURCE_DIR}/src/*.cpp")
add_library(SuperHeroV SHARED ${SHV_SOURCES})

target_include_directories(SuperHeroV PRIVATE
    "${SHV_INC}"
    "${CMAKE_SOURCE_DIR}/src/core"
    "${CMAKE_SOURCE_DIR}/src/config"
)
target_link_libraries(SuperHeroV PRIVATE "${SHV_LIB}" winmm)
target_compile_definitions(SuperHeroV PRIVATE NOMINMAX WIN32_LEAN_AND_MEAN _CRT_SECURE_NO_WARNINGS)
target_compile_options(SuperHeroV PRIVATE /utf-8 /W3 /permissive)

# Статический рантайм — не нужен VC++ Redistributable
set_property(TARGET SuperHeroV PROPERTY MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")

# На выходе SuperHeroV.asi
set_target_properties(SuperHeroV PROPERTIES PREFIX "" SUFFIX ".asi")

add_custom_command(TARGET SuperHeroV POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
            "${CMAKE_SOURCE_DIR}/SuperHeroV.ini" "$<TARGET_FILE_DIR:SuperHeroV>/SuperHeroV.ini"
    COMMAND ${CMAKE_COMMAND} -E copy_directory
            "${CMAKE_SOURCE_DIR}/anims" "$<TARGET_FILE_DIR:SuperHeroV>/anims")
