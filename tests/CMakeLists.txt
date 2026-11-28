include(FetchContent)

FetchContent_Declare(
  googletest
  GIT_REPOSITORY https://github.com/google/googletest.git
  GIT_TAG v1.15.2
  GIT_SHALLOW TRUE
)
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

add_executable(cppstarter_tests test_greeter.cpp test_cli.cpp)
target_link_libraries(cppstarter_tests PRIVATE cppstarter GTest::gtest_main)
include(GoogleTest)
gtest_discover_tests(cppstarter_tests)

add_test(NAME cli_contract
         COMMAND bash ${CMAKE_CURRENT_SOURCE_DIR}/cli_test.sh
                 $<TARGET_FILE:cppstarter_cli>)

add_test(NAME package_consumer
         COMMAND bash ${CMAKE_CURRENT_SOURCE_DIR}/package_test.sh
                 ${PROJECT_SOURCE_DIR})
