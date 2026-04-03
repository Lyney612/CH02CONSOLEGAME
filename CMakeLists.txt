cmake_minimum_required(VERSION 3.10)
project(CH02CONSOLEGAME)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 调试配置
if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Debug)
endif()

# 1. 告诉 CMake 头文件 (.h) 去哪个文件夹里找
include_directories(${PROJECT_SOURCE_DIR}/include)
# 2. 自动收集 src 目录下所有的 .cpp 源文件存入变量 SOURCES 中
file(GLOB SOURCES "src/*.cpp")
# 3. 将收集到的所有 .cpp 文件一起编译成可执行文件
add_executable(CH02CONSOLEGAME ${SOURCES})

# 原有的单文件编译方式，已被上面更通用的方式替代
# add_executable(CH02CONSOLEGAME src/main.cpp) 

# 调试信息
if(MSVC)
    target_compile_options(CH02CONSOLEGAME PRIVATE /W4 /ZI /DEBUG)
else()
    target_compile_options(CH02CONSOLEGAME PRIVATE -g -O0 -Wall)
endif()
