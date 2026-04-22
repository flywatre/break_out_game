cmake_minimum_required(VERSION 3.16)
project(Breakout VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(THIRD_PARTY_DIR ${CMAKE_SOURCE_DIR}/third_party)

find_package(raylib QUIET)
if(NOT raylib_FOUND)
    if(EXISTS ${THIRD_PARTY_DIR}/lib/libraylib.a OR EXISTS ${THIRD_PARTY_DIR}/lib/raylib.lib)
        add_library(raylib STATIC IMPORTED)
        if(EXISTS ${THIRD_PARTY_DIR}/lib/libraylib.a)
            set_target_properties(raylib PROPERTIES
                IMPORTED_LOCATION ${THIRD_PARTY_DIR}/lib/libraylib.a
            )
        elseif(EXISTS ${THIRD_PARTY_DIR}/lib/raylib.lib)
            set_target_properties(raylib PROPERTIES
                IMPORTED_LOCATION ${THIRD_PARTY_DIR}/lib/raylib.lib
            )
        endif()
        set_target_properties(raylib PROPERTIES
            INTERFACE_INCLUDE_DIRECTORIES ${THIRD_PARTY_DIR}
        )
    else()
        message(FATAL_ERROR "Could not find raylib. Please install raylib or place it in ${THIRD_PARTY_DIR}/lib")
    endif()
endif()

set(SOURCES
    src/main.cpp
    src/config/configloader.cpp
    src/particle/particle.cpp
    src/powerup/powerup.cpp
    src/powerup/powerupfactory.cpp
    src/powerup/powerupsystem.cpp
    src/ball/ball.cpp
    src/brick/brick.cpp
    src/paddle/paddle.cpp
    src/game/game.cpp
)

add_executable(Breakout ${SOURCES})

target_include_directories(Breakout PRIVATE
    ${CMAKE_SOURCE_DIR}/src
    ${CMAKE_SOURCE_DIR}/src/config
    ${CMAKE_SOURCE_DIR}/src/particle
    ${CMAKE_SOURCE_DIR}/src/powerup
    ${CMAKE_SOURCE_DIR}/src/ball
    ${CMAKE_SOURCE_DIR}/src/brick
    ${CMAKE_SOURCE_DIR}/src/paddle
    ${CMAKE_SOURCE_DIR}/src/game
    ${THIRD_PARTY_DIR}
)

target_link_libraries(Breakout PRIVATE raylib)

# 为 Windows 添加必要的系统库
if(WIN32)
    target_link_libraries(Breakout PRIVATE winmm opengl32 gdi32)
endif()

# 如果存在 raylib.dll，拷贝到输出目录
if(WIN32 AND EXISTS ${THIRD_PARTY_DIR}/lib/raylib.dll)
    add_custom_command(TARGET Breakout POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
            ${THIRD_PARTY_DIR}/lib/raylib.dll
            $<TARGET_FILE_DIR:Breakout>
    )
endif()

# 拷贝 data 目录
add_custom_command(TARGET Breakout POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        ${CMAKE_SOURCE_DIR}/data
        $<TARGET_FILE_DIR:Breakout>/data
)