cmake_minimum_required(VERSION 3.10)
project(ThreadedBinaryTree LANGUAGES CXX)

# C++17 标准
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# 编译选项
if (MSVC)
    add_compile_options(/W4 /O2)
else()
    add_compile_options(-Wall -Wextra -pedantic -O2)
endif()

# 可执行文件
add_executable(threaded_tree_demo main.cpp)

# 安装规则 (可选)
install(TARGETS threaded_tree_demo DESTINATION bin)
