cmake_minimum_required(VERSION 3.15)
project(Lab05_Stack_MemoryResource CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Основная программа демонстрации
add_executable(lab05_demo
    src/main.cpp
    src/DynamicMapMemoryResource.cpp
)

target_include_directories(lab05_demo PRIVATE include)

# Флаги для MSVC
if(MSVC)
    target_compile_options(lab05_demo PRIVATE /W4 /EHsc /Zc:__cplusplus)
endif()

# Добавляем тесты
add_subdirectory(tests)
