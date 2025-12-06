cmake_minimum_required(VERSION 3.16)
project(DungeonEditor)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wall -Wextra -Werror")

add_library(dungeon_lib
    src/NPC.cpp
    src/Orc.cpp
    src/Knight.cpp
    src/Bear.cpp
    src/NPCFactory.cpp
    src/BattleVisitor.cpp
    src/Observer.cpp
    src/SimpleRenderer.cpp
    src/Game.cpp
)

target_include_directories(dungeon_lib PUBLIC include)

add_executable(dungeon_demo
    src/main.cpp
)

add_executable(renderer_demo_lab6
    src/renderer_demo.cpp
)

target_link_libraries(dungeon_demo dungeon_lib)
target_link_libraries(renderer_demo_lab6 dungeon_lib)

find_package(GTest QUIET)

if(GTest_FOUND)
    enable_testing()
    
    add_executable(dungeon_tests
        tests/test_dungeon.cpp
    )
    
    target_link_libraries(dungeon_tests 
        dungeon_lib 
        GTest::gtest 
        GTest::gtest_main
    )
    
    include(GoogleTest)
    gtest_discover_tests(dungeon_tests)
    
    message(STATUS "Google Test найден. Тесты будут собраны.")
else()
    message(WARNING "Google Test не найден. Тесты не будут собраны.")
    message(STATUS "Для установки Google Test выполните:")
    message(STATUS "  Ubuntu/Debian: sudo apt-get install libgtest-dev")
    message(STATUS "  macOS: brew install googletest")
endif()

if(TARGET dungeon_tests)
    add_custom_target(run_tests
        COMMAND dungeon_tests
        DEPENDS dungeon_tests
        COMMENT "Запуск тестов"
    )
endif()
