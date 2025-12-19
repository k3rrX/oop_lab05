# Настройка Google Test
include(FetchContent)
FetchContent_Declare(
    googletest
    GIT_REPOSITORY https://github.com/google/googletest.git
    GIT_TAG release-1.12.1
)

# Для Windows
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

# Тесты для MemoryResource
add_executable(test_memory_resource
    test_memory_resource.cpp
    ../src/DynamicMapMemoryResource.cpp
)

target_include_directories(test_memory_resource
    PRIVATE 
    ../include
    ${googletest_SOURCE_DIR}/googletest/include
)

target_link_libraries(test_memory_resource
    PRIVATE
    GTest::gtest_main
)

# Простые тесты для Stack
add_executable(test_stack_basic
    test_stack_basic.cpp
    ../src/DynamicMapMemoryResource.cpp
)

target_include_directories(test_stack_basic
    PRIVATE 
    ../include
    ${googletest_SOURCE_DIR}/googletest/include
)

target_link_libraries(test_stack_basic
    PRIVATE
    GTest::gtest_main
)

# Добавляем тесты в CTest
include(GoogleTest)
gtest_discover_tests(test_memory_resource)
gtest_discover_tests(test_stack_basic)
