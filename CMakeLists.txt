cmake_minimum_required(VERSION 3.10)

# 项目名称
project(WordFrequencyCounter)

# 设置C++标准
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)

# 可执行文件
add_executable(word_count word_count.cpp)

# 编译选项
if(MSVC)
    target_compile_options(word_count PRIVATE /W4)
else()
    target_compile_options(word_count PRIVATE -Wall -Wextra -pedantic)
endif()
