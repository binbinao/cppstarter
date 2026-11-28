cmake_minimum_required(VERSION 3.25)
project(cppstarter VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

option(CPPSTARTER_WERROR "Treat warnings as errors" OFF)

include(cmake/Warnings.cmake)

add_library(cppstarter src/greeter.cpp src/cli.cpp)
target_include_directories(cppstarter PUBLIC include)
add_warnings(cppstarter)

add_executable(cppstarter_cli src/main.cpp)
target_link_libraries(cppstarter_cli PRIVATE cppstarter)
target_compile_definitions(cppstarter_cli PRIVATE CPPSTARTER_VERSION="${PROJECT_VERSION}")
set_target_properties(cppstarter_cli PROPERTIES OUTPUT_NAME cppstarter)
add_warnings(cppstarter_cli)

include(CTest)
if(BUILD_TESTING)
  add_subdirectory(tests)
endif()
