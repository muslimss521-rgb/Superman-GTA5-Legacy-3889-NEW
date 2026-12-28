cmake_minimum_required(VERSION 3.20)
project(BlackWhite LANGUAGES CXX)
if(NOT MSVC OR NOT CMAKE_SIZEOF_VOID_P EQUAL 8)
    message(FATAL_ERROR "Use Visual Studio x64")
endif()
add_custom_command(OUTPUT "${CMAKE_CURRENT_BINARY_DIR}/ScriptHookV.lib"
    COMMAND "${CMAKE_AR}" /NOLOGO /MACHINE:X64 /DEF:${CMAKE_CURRENT_SOURCE_DIR}/src/ScriptHookV.def /OUT:${CMAKE_CURRENT_BINARY_DIR}/ScriptHookV.lib
    DEPENDS src/ScriptHookV.def VERBATIM)
add_custom_target(ImportLibrary DEPENDS "${CMAKE_CURRENT_BINARY_DIR}/ScriptHookV.lib")
add_library(BlackWhite SHARED src/BlackWhite.cpp)
add_dependencies(BlackWhite ImportLibrary)
target_compile_features(BlackWhite PRIVATE cxx_std_17)
target_compile_definitions(BlackWhite PRIVATE _CRT_SECURE_NO_WARNINGS)
target_link_libraries(BlackWhite PRIVATE winmm user32 "${CMAKE_CURRENT_BINARY_DIR}/ScriptHookV.lib")
set_target_properties(BlackWhite PROPERTIES PREFIX "" SUFFIX ".asi" MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
add_custom_command(TARGET BlackWhite POST_BUILD COMMAND "${CMAKE_COMMAND}" -E copy_if_different
    "${CMAKE_CURRENT_SOURCE_DIR}/BlackWhite.ini" "$<TARGET_FILE_DIR:BlackWhite>/BlackWhite.ini")
