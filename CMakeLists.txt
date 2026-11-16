cmake_minimum_required(VERSION 3.21)

set(CMAKE_TOOLCHAIN_FILE "/Users/skudd/vcpkg/scripts/buildsystems/vcpkg.cmake" CACHE STRING "")

project(Middlestone VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Fetch Git Version
find_package(Git QUIET)
if(GIT_FOUND AND EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/.git")
    execute_process(COMMAND ${GIT_EXECUTABLE} describe --tags --always --dirty WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR} OUTPUT_VARIABLE GIT_VERSION OUTPUT_STRIP_TRAILING_WHITESPACE)
    execute_process(COMMAND ${GIT_EXECUTABLE} rev-parse --short HEAD WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR} OUTPUT_VARIABLE GIT_HASH OUTPUT_STRIP_TRAILING_WHITESPACE)
else()
    set(GIT_VERSION "v0.0.0-unknown")
    set(GIT_HASH "unknown")
endif()

configure_file(${CMAKE_CURRENT_SOURCE_DIR}/game/include/Core/Version.h ${CMAKE_CURRENT_BINARY_DIR}/generated/Version.h @ONLY)

find_package(raylib 5.5 CONFIG REQUIRED)
find_package(imgui CONFIG REQUIRED)
find_package(glfw3 CONFIG REQUIRED)
find_package(box2d CONFIG REQUIRED)
find_package(nlohmann_json CONFIG REQUIRED)

set(SOURCES
    game/src/main.cpp
    game/src/core/Engine.cpp
    game/src/core/DisplayManager.cpp
    game/src/core/SceneManager.cpp
    game/src/core/Menu.cpp
    game/src/core/Timer.cpp
    game/src/entities/BaseEnemy.cpp
    game/src/entities/PlayerShip.cpp
    game/src/entities/ProjectileManager.cpp
    game/src/level/Level.cpp
    vendor/rlImGui/rlImGui.cpp
    # List scenes here
    game/scenes/SceneTemplate.cpp
    game/scenes/ScenePlayerTest.cpp
    game/scenes/SceneEngineTest.cpp
    game/scenes/SceneMainMenu.cpp
    game/scenes/SceneLevel1.cpp
    game/scenes/SceneMarcosTest.cpp
)

add_executable(${PROJECT_NAME} MACOSX_BUNDLE ${SOURCES})

if(APPLE)
    set(ASSET_DEST "$<TARGET_BUNDLE_CONTENT_DIR:${PROJECT_NAME}>/Resources/game/assets")
    set(JSON_DEST "$<TARGET_BUNDLE_CONTENT_DIR:${PROJECT_NAME}>/Resources/game/json")
else()
    set(ASSET_DEST "$<TARGET_FILE_DIR:${PROJECT_NAME}>/game/assets")
    set(JSON_DEST "$<TARGET_FILE_DIR:${PROJECT_NAME}>/game/json")
endif()

add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E remove_directory "${ASSET_DEST}"
    COMMAND ${CMAKE_COMMAND} -E make_directory "${ASSET_DEST}"
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${CMAKE_SOURCE_DIR}/game/assets"
        "${ASSET_DEST}"
    COMMENT "Syncing game/assets to build output..."
)
add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E remove_directory "${JSON_DEST}"
    COMMAND ${CMAKE_COMMAND} -E make_directory "${JSON_DEST}"
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${CMAKE_SOURCE_DIR}/game/json"
        "${JSON_DEST}"
    COMMENT "Syncing game/json to build output..."
)

target_include_directories(${PROJECT_NAME} PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/game/include
    ${CMAKE_CURRENT_SOURCE_DIR}/vendor
    ${CMAKE_CURRENT_BINARY_DIR}/generated
)

target_link_libraries(${PROJECT_NAME} PRIVATE
    raylib
    imgui::imgui
    glfw
    box2d::box2d
    nlohmann_json::nlohmann_json
)

if(APPLE)
    target_link_libraries(${PROJECT_NAME} PRIVATE
            "-framework Cocoa"
            "-framework IOKit"
            "-framework CoreVideo"
            "-framework OpenGL"
            "-framework CoreFoundation"
            "-framework AppKit"
    )
endif()