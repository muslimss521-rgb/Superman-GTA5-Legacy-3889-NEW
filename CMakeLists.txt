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
    enable_language(RC)
    add_library(Superman SHARED src/effects/landing.rc src/core/dllmain.cpp ${FLIGHT_SOURCES})
    configure_flight(Superman)
    target_include_directories(Superman PRIVATE src/effects)
    target_compile_definitions(Superman PRIVATE SUPERMAN_LANDING_AUDIO)
    target_compile_definitions(Superman PRIVATE SUPERMAN_HEAT_TRACE)
    target_link_libraries(Superman PRIVATE "${SCRIPHOOKV_SDK_DIR}/lib/ScriptHookV.lib" user32 winmm)
    set_target_properties(Superman PROPERTIES PREFIX "" SUFFIX ".asi")
elseif(NOT FLIGHT_HOST_TESTS)
    message(FATAL_ERROR "Superman.asi requires MSVC x64. For portable tests set FLIGHT_HOST_TESTS=ON.")
endif()

if(FLIGHT_HOST_TESTS)
    enable_testing()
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

# Alternate install profile. The user's external ASI is never linked or committed.
if(WIN32 AND MSVC)
    add_library(SkywardPose SHARED EXCLUDE_FROM_ALL src/full/pose.cpp)
    configure_flight(SkywardPose)
    target_link_libraries(SkywardPose PRIVATE "${SCRIPHOOKV_SDK_DIR}/lib/ScriptHookV.lib")
    set_target_properties(SkywardPose PROPERTIES PREFIX "" SUFFIX ".asi")
    set(FULL_ENGINE "" CACHE FILEPATH "User-supplied Superman.asi beside its original INI")
    if(FULL_ENGINE)
        find_package(Python3 REQUIRED COMPONENTS Interpreter)
        add_custom_target(FullProfile
            COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tools/full_profile.py"
                    "${FULL_ENGINE}" "$<TARGET_FILE:SkywardPose>"
                    "${CMAKE_CURRENT_BINARY_DIR}/FullProfile"
            DEPENDS SkywardPose VERBATIM)
    endif()
endif()

if(FLIGHT_HOST_TESTS)
    add_executable(pose_tests tests/full/pose_test.cpp)
    target_compile_features(pose_tests PRIVATE cxx_std_17)
    target_include_directories(pose_tests PRIVATE tests/full src)
    add_test(NAME full_pose COMMAND pose_tests)
endif()
