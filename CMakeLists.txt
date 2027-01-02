cmake_minimum_required(VERSION 3.20)
project(BlackWhite LANGUAGES CXX)
if(NOT MSVC OR NOT CMAKE_SIZEOF_VOID_P EQUAL 8)
    message(FATAL_ERROR "Use Visual Studio x64")
endif()
add_custom_command(OUTPUT "${CMAKE_CURRENT_BINARY_DIR}/ScriptHookV.lib"
    COMMAND "${CMAKE_AR}" /NOLOGO /MACHINE:X64 /DEF:${CMAKE_CURRENT_SOURCE_DIR}/src/ScriptHookV.def /OUT:${CMAKE_CURRENT_BINARY_DIR}/ScriptHookV.lib
    DEPENDS src/ScriptHookV.def VERBATIM)
add_custom_target(ImportLibrary DEPENDS "${CMAKE_CURRENT_BINARY_DIR}/ScriptHookV.lib")
find_package(Python3 REQUIRED COMPONENTS Interpreter)
set(FLIGHT_DATA "${CMAKE_CURRENT_BINARY_DIR}/flight_data.inc")
add_custom_command(OUTPUT "${FLIGHT_DATA}"
    COMMAND "${Python3_EXECUTABLE}" -B buildtools/embed_flight.py "${FLIGHT_DATA}"
    DEPENDS buildtools/embed_flight.py src/effects/flight.hlsl particles/maps.py particles/blackwhitefx.ypt
    WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}" VERBATIM)
add_custom_target(FlightData DEPENDS "${FLIGHT_DATA}")
add_library(BlackWhite SHARED src/BlackWhite.cpp src/effects/screen_d3d.cpp)
add_executable(RenderTest EXCLUDE_FROM_ALL tests/render.cpp)
target_link_libraries(RenderTest PRIVATE d3d11)
foreach(target BlackWhite RenderTest)
    add_dependencies(${target} FlightData)
    target_compile_features(${target} PRIVATE cxx_std_17)
    target_include_directories(${target} PRIVATE "${CMAKE_CURRENT_BINARY_DIR}")
endforeach()
add_dependencies(BlackWhite ImportLibrary)
target_compile_definitions(BlackWhite PRIVATE _CRT_SECURE_NO_WARNINGS)
target_link_libraries(BlackWhite PRIVATE winmm user32 "${CMAKE_CURRENT_BINARY_DIR}/ScriptHookV.lib")
set_target_properties(BlackWhite PROPERTIES PREFIX "" SUFFIX ".asi" MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
add_custom_command(TARGET BlackWhite POST_BUILD COMMAND "${CMAKE_COMMAND}" -E copy_if_different
    "${CMAKE_CURRENT_SOURCE_DIR}/BlackWhite.ini" "${CMAKE_CURRENT_SOURCE_DIR}/Superman.ini"
    "$<TARGET_FILE_DIR:BlackWhite>")
