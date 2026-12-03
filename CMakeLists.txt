cmake_minimum_required(VERSION 3.20)
project(MonsterCX4 VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_EXTENSIONS OFF)

option(MONSTERCX4_BUILD_TESTS "Build MonsterCX4 tests" ON)

add_executable(MonsterCX4
    src/main.cpp
    src/platform/cpu_info.cpp
    src/memory/memory_manager.cpp
    src/memory/host_memory.cpp
)
target_include_directories(MonsterCX4 PRIVATE include)
target_compile_features(MonsterCX4 PRIVATE cxx_std_17)

if(MSVC)
    target_compile_options(MonsterCX4 PRIVATE /W4 /permissive-)
else()
    target_compile_options(MonsterCX4 PRIVATE -Wall -Wextra -Wpedantic)
endif()

if(MONSTERCX4_BUILD_TESTS)
    enable_testing()
    add_executable(monstercx4_tests
        tests/core_tests.cpp
        src/memory/memory_manager.cpp
        src/memory/host_memory.cpp
        src/memory/memory_pressure.cpp
    )
    target_include_directories(monstercx4_tests PRIVATE include)
    target_compile_features(monstercx4_tests PRIVATE cxx_std_17)
    if(MSVC)
        target_compile_options(monstercx4_tests PRIVATE /W4 /permissive-)
    else()
        target_compile_options(monstercx4_tests PRIVATE -Wall -Wextra -Wpedantic)
    endif()
    add_test(NAME core_tests COMMAND monstercx4_tests)
endif()
