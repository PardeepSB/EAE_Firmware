# Test targets for the cooling system project

# Canbus Test
add_executable(test_canbus test_canbus.cpp)
target_include_directories(test_canbus PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(test_canbus PRIVATE app_lib GTest::gtest_main)
gtest_discover_tests(test_canbus)

# Cooling Test
add_executable(test_cooling test_cooling.cpp)
target_include_directories(test_cooling PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(test_cooling PRIVATE app_lib GTest::gtest_main)
gtest_discover_tests(test_cooling)

# PID Test
add_executable(test_pid test_pid.cpp)
target_include_directories(test_pid PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(test_pid PRIVATE app_lib GTest::gtest_main)
gtest_discover_tests(test_pid)
