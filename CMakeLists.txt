cmake_minimum_required(VERSION 3.10)
project(CH02CONSOLEGAME)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 调试配置
if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Debug)
endif()

# ==================== 【V2.0 目录支持】 ====================
# 1. 告诉 CMake 这四个新文件夹里都有头文件
include_directories(
    ${PROJECT_SOURCE_DIR}/core
    ${PROJECT_SOURCE_DIR}/systems
    ${PROJECT_SOURCE_DIR}/gameplay
    ${PROJECT_SOURCE_DIR}/persistence
)

# 2. 自动收集根目录以及四个新文件夹下的所有 .cpp 源文件
file(GLOB SOURCES
    "*.cpp"
    "core/*.cpp"
    "systems/*.cpp"
    "gameplay/*.cpp"
    "persistence/*.cpp"
)

# 3. 编译
add_executable(CH02CONSOLEGAME ${SOURCES})
# ==========================================================

# 调试信息
if(MSVC)
    target_compile_options(CH02CONSOLEGAME PRIVATE /W4 /ZI /DEBUG)
else()
    target_compile_options(CH02CONSOLEGAME PRIVATE -g -O0 -Wall)
endif()
