cmake_minimum_required(VERSION 3.20)
project(spsc_queue LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

include(FetchContent)
FetchContent_Declare(
    googletest
    URL https://github.com/google/googletest/archive/refs/tags/v1.15.2.zip
)
FetchContent_MakeAvailable(googletest)

add_compile_options(-Wall -Wextra -Wpedantic)
include_directories(include)

enable_testing()
include(GoogleTest)

file(GLOB APP_SOURCES CONFIGURE_DEPENDS *.cpp)
foreach(src IN LISTS APP_SOURCES)
    get_filename_component(name ${src} NAME_WE)
    add_executable(${name} ${src})
endforeach()

file(GLOB TEST_SOURCES CONFIGURE_DEPENDS tests/*.cpp)
foreach(src IN LISTS TEST_SOURCES)
    get_filename_component(name ${src} NAME_WE)
    add_executable(${name} ${src})
    target_link_libraries(${name} PRIVATE GTest::gtest_main)
    gtest_discover_tests(${name})
endforeach()
