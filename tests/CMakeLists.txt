# look for Google Test on the machine, otherwise download it
find_package(GTest QUIET)
if(NOT GTest_FOUND)
    message(STATUS "Google Test not found, downloading...")
    include(FetchContent)
    FetchContent_Declare(
            googletest
            GIT_REPOSITORY https://github.com/google/googletest.git
            GIT_TAG v1.14.0
    )
    # Force the same CRT runtime as the project under MSVC
    set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
    FetchContent_MakeAvailable(googletest)
    message(STATUS "Google Test downloaded.")
else()
    message(STATUS "Google Test found")
endif()

include(GoogleTest)

# rule tests (Adnane)
add_executable(test_rule "test_rule.cpp")
target_link_libraries(test_rule PRIVATE ctrl::core GTest::gtest_main)
gtest_discover_tests(test_rule)

# ranking tests (Marwane)
add_executable(test_ranking "test_ranking.cpp")
target_link_libraries(test_ranking PRIVATE ctrl::core GTest::gtest_main)
gtest_discover_tests(test_ranking)

# history and storage tests (Khaled)
add_executable(test_history "test_history.cpp")
target_link_libraries(test_history PRIVATE ctrl::core GTest::gtest_main)
gtest_discover_tests(test_history)

add_executable(test_storage "test_storage.cpp")
target_link_libraries(test_storage PRIVATE ctrl::core GTest::gtest_main)
gtest_discover_tests(test_storage)

# input tests (Adnane)
add_executable(test_input "test_input.cpp")
target_link_libraries(test_input PRIVATE ctrl::interface GTest::gtest_main)
gtest_discover_tests(test_input)
