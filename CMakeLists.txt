cmake_minimum_required(VERSION 3.10)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

project(cooling_system)

# Add app subdirectory
add_subdirectory(app)

# Create executable target using app directory
add_executable(cooling_system)
target_sources(cooling_system PRIVATE app/main.cpp)
target_link_libraries(cooling_system PRIVATE app_lib)

# Make headers visible to executable
target_include_directories(cooling_system PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
target_compile_options(cooling_system PRIVATE -Wall -Wextra)

# Unit Tests (Can be disabled by setting option to OFF)
option(BUILD_TESTS "Build unit tests" ON)
if(BUILD_TESTS)
    find_package(GTest)
    if(GTest_FOUND)
        enable_testing()
        include(GoogleTest)
        add_subdirectory(test)
    else()
        message(STATUS "GTest not found.")
    endif()
endif()
