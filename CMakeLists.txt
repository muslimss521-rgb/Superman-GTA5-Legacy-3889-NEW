cmake_minimum_required(VERSION 3.21)
project(SupermanGTA5Legacy VERSION 1.0.0 LANGUAGES CXX)

option(FLIGHT_HOST_TESTS "Build native-call simulation tests" OFF)
set(SCRIPHOOKV_SDK_DIR "${CMAKE_CURRENT_SOURCE_DIR}/sdk/ScriptHookV" CACHE PATH "Classic ScriptHookV SDK")
set(FLIGHT_SOURCES
    src/config/flight_config.cpp
    src/config/heat_config.cpp
    src/lasers/heat_vision.cpp
    src/lasers/heat_hits.cpp
    src/lasers/heat_render.cpp
    src/lasers/heat_probes.cpp
    src/flight/flight_controller.cpp
    src/animation/animation_controller.cpp
    src/effects/flight_effects_controller.cpp
    src/core/runtime.cpp)

function(configure_flight target)
    target_compile_features(${target} PRIVATE cxx_std_17)
    target_include_directories(${target} PRIVATE src)
    target_include_directories(${target} SYSTEM PRIVATE "${SCRIPHOOKV_SDK_DIR}/inc")
    target_compile_definitions(${target} PRIVATE WIN32_LEAN_AND_MEAN NOMINMAX)
    if(MSVC)
        target_compile_options(${target} PRIVATE /utf-8 /permissive- /W4 /EHsc)
    else()
        target_compile_options(${target} PRIVATE -Wall -Wextra -Wpedantic -fno-strict-aliasing)
    endif()
endfunction()

if(NOT CMAKE_SIZEOF_VOID_P EQUAL 8)
    message(FATAL_ERROR "Configure the project for x64.")
endif()
if(WIN32 AND MSVC)
    add_library(Superman SHARED src/blackwhite/blackwhite.cpp)
    configure_flight(Superman)
    target_compile_definitions(Superman PRIVATE _CRT_SECURE_NO_WARNINGS)
    add_custom_command(TARGET Superman POST_BUILD
        COMMAND "${CMAKE_COMMAND}" -E copy_if_different "${CMAKE_CURRENT_SOURCE_DIR}/Superman.ini" "$<TARGET_FILE_DIR:Superman>/Superman.ini")
    target_link_libraries(Superman PRIVATE "${SCRIPHOOKV_SDK_DIR}/lib/ScriptHookV.lib" user32 winmm)
    set_target_properties(Superman PROPERTIES PREFIX "" SUFFIX ".asi")
elseif(NOT FLIGHT_HOST_TESTS)
    message(FATAL_ERROR "Superman.asi requires MSVC x64. For portable tests set FLIGHT_HOST_TESTS=ON.")
endif()

if(FLIGHT_HOST_TESTS)
    enable_testing()
    add_executable(blackwhite_tests tests/blackwhite.cpp)
    target_compile_features(blackwhite_tests PRIVATE cxx_std_17)
    target_compile_definitions(blackwhite_tests PRIVATE _CRT_SECURE_NO_WARNINGS)
    add_test(NAME blackwhite COMMAND blackwhite_tests)
    add_executable(flight_tests tests/flight_tests.cpp ${FLIGHT_SOURCES})
    # Only the test target substitutes the external DLL. Never change the installed SDK.
    if(MSVC)
        set(test_sdk "${CMAKE_CURRENT_BINARY_DIR}/test-sdk")
        file(MAKE_DIRECTORY "${test_sdk}")
        foreach(header IN ITEMS types.h nativeCaller.h natives.h)
            configure_file("${SCRIPHOOKV_SDK_DIR}/inc/${header}" "${test_sdk}/${header}" COPYONLY)
        endforeach()
        file(READ "${SCRIPHOOKV_SDK_DIR}/inc/main.h" test_main)
        string(REPLACE "__declspec(dllimport)" "" test_main "${test_main}")
        file(WRITE "${test_sdk}/main.h" "${test_main}")
        target_include_directories(flight_tests BEFORE PRIVATE "${test_sdk}")
    endif()
    target_include_directories(flight_tests BEFORE PRIVATE tests/host)
    configure_flight(flight_tests)
    add_test(NAME flight COMMAND flight_tests)
    add_test(NAME heat_vision COMMAND flight_tests heat)
endif()

