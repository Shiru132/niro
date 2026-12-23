cmake_minimum_required(VERSION 3.16)

project(Niro LANGUAGES CXX)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Dependencies
include(FetchContent)

FetchContent_Declare(
    nlohmann_json
    GIT_REPOSITORY https://github.com/nlohmann/json.git
    GIT_TAG v3.12.0
)

FetchContent_MakeAvailable(nlohmann_json)

FetchContent_Declare(
    GoogleTest
    GIT_REPOSITORY https://github.com/google/googletest
    GIT_TAG v1.18.0
)

FetchContent_MakeAvailable(GoogleTest)

# Core library
add_library(NiroCore
    src/Core/IdGenerator.cpp
    src/Items/ItemInstance.cpp
    src/Items/ItemDefinition.cpp
    src/Items/ItemLoader.cpp
    src/Items/ItemRegistry.cpp
    src/Inventory/Inventory.cpp
    src/Inventory/Equipment.cpp
    src/Classes/ClassDefinition.cpp
    src/Classes/ClassLoader.cpp
    src/Classes/ClassRegistry.cpp
    src/Characters/Character.cpp
    src/Characters/ExpCalculator.cpp
    src/Monsters/Monster.cpp
    src/Monsters/MonsterLoader.cpp
    src/Monsters/MonsterRegistry.cpp
    src/Combat/CombatSystem.cpp
    src/Combat/Battler.cpp
    src/Combat/CombatSession.cpp
    src/Game/GameController.cpp
)

target_include_directories(NiroCore PUBLIC include)

target_link_libraries(NiroCore
    PUBLIC
        nlohmann_json::nlohmann_json
)

# Main application
add_executable(Niro
    main.cpp
)

target_link_libraries(Niro
    PRIVATE
        NiroCore
        nlohmann_json::nlohmann_json
)

# Unit tests
add_executable(NiroTests
    tests/core/TypesTests.cpp
    tests/items/ItemDefinitionTest.cpp
    tests/items/ItemInstanceTest.cpp
    tests/inventory/InventoryTest.cpp
    tests/classes/ClassDefinitionTest.cpp
    tests/classes/ClassLoaderTest.cpp
    tests/classes/ClassRegistryTest.cpp
    tests/characters/CharacterTests.cpp
    tests/inventory/EquipmentTest.cpp
   
)

target_link_libraries(NiroTests
    PRIVATE
        NiroCore
        GTest::gtest_main
        nlohmann_json::nlohmann_json
)

# Warnings
if(MSVC)
    target_compile_options(NiroCore PRIVATE /W4)
    target_compile_options(Niro PRIVATE /W4)
    target_compile_options(NiroTests PRIVATE /W4)
else()
    target_compile_options(NiroCore PRIVATE -Wall -Wextra -Wpedantic)
    target_compile_options(Niro PRIVATE -Wall -Wextra -Wpedantic)
    target_compile_options(NiroTests PRIVATE -Wall -Wextra -Wpedantic)
endif()

# Testing
enable_testing()

include(GoogleTest)
gtest_discover_tests(NiroTests WORKING_DIRECTORY "${CMAKE_SOURCE_DIR}")

add_custom_target(run_tests ALL
    COMMAND "${CMAKE_CTEST_COMMAND}" --output-on-failure
    DEPENDS NiroTests
    WORKING_DIRECTORY "${CMAKE_BINARY_DIR}"
    USES_TERMINAL
)
