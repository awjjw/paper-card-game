cmake_minimum_required(VERSION 3.20)

set(APP_NAME CardRequirementOneDemo)

project(${APP_NAME})

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(NOT DEFINED COCOS2DX_ROOT_PATH)
    if(DEFINED ENV{COCOS_X_ROOT} AND EXISTS "$ENV{COCOS_X_ROOT}/cocos/CMakeLists.txt")
        file(TO_CMAKE_PATH "$ENV{COCOS_X_ROOT}" COCOS2DX_ROOT_PATH)
    else()
        set(COCOS2DX_ROOT_PATH "D:/cocos2d-x-3.17.2" CACHE PATH "Path to the cocos2d-x root")
    endif()
endif()

if(NOT EXISTS "${COCOS2DX_ROOT_PATH}/cocos/CMakeLists.txt")
    message(FATAL_ERROR
        "COCOS2DX_ROOT_PATH must point to a cocos2d-x 3.17.2 checkout. "
        "Current value: ${COCOS2DX_ROOT_PATH}")
endif()

set(CMAKE_MODULE_PATH ${COCOS2DX_ROOT_PATH}/cmake/Modules/)

include(CocosBuildSet)
add_subdirectory(${COCOS2DX_ROOT_PATH}/cocos ${ENGINE_BINARY_PATH}/cocos/core)

set(GAME_RES_FOLDER
    "${CMAKE_CURRENT_SOURCE_DIR}/Resources"
)

if(APPLE OR WINDOWS)
    cocos_mark_multi_resources(common_res_files RES_TO "Resources" FOLDERS ${GAME_RES_FOLDER})
endif()

file(GLOB_RECURSE GAME_SOURCE CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/Classes/*.cpp"
)

file(GLOB_RECURSE GAME_HEADER CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/Classes/*.h"
)

if(WINDOWS)
    list(APPEND GAME_HEADER
        proj.win32/main.h
    )
    list(APPEND GAME_SOURCE
        proj.win32/main.cpp
        ${common_res_files}
    )
else()
    message(FATAL_ERROR "This repository currently includes only the Win32 app entry point.")
endif()

set(all_code_files
    ${GAME_HEADER}
    ${GAME_SOURCE}
)

add_executable(${APP_NAME} ${all_code_files})

target_link_libraries(${APP_NAME} cocos2d)

target_include_directories(${APP_NAME}
    PRIVATE Classes
)

setup_cocos_app_config(${APP_NAME})

if(WINDOWS)
    cocos_copy_target_dll(${APP_NAME})
    set(APP_RES_DIR "$<TARGET_FILE_DIR:${APP_NAME}>/Resources")
    cocos_copy_target_res(${APP_NAME} COPY_TO ${APP_RES_DIR} FOLDERS ${GAME_RES_FOLDER})
endif()
