cmake_minimum_required(VERSION 3.25)
project(cppstarter LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

option(CPPSTARTER_WERROR "Treat warnings as errors" OFF)

include(cmake/Warnings.cmake)

add_library(cppstarter src/greeter.cpp)
target_include_directories(cppstarter PUBLIC include)
add_warnings(cppstarter)

include(CTest)
if(BUILD_TESTING)
  add_subdirectory(tests)
endif()
