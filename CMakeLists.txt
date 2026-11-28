cmake_minimum_required(VERSION 3.25)
project(cppstarter VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

option(CPPSTARTER_WERROR "Treat warnings as errors" OFF)

include(cmake/Warnings.cmake)
include(GNUInstallDirs)
include(CMakePackageConfigHelpers)

add_library(cppstarter src/greeter.cpp src/cli.cpp)
target_include_directories(cppstarter PUBLIC
  $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
  $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>)
target_compile_features(cppstarter PUBLIC cxx_std_20)
add_warnings(cppstarter)

add_executable(cppstarter_cli src/main.cpp)
target_link_libraries(cppstarter_cli PRIVATE cppstarter)
target_compile_definitions(cppstarter_cli PRIVATE CPPSTARTER_VERSION="${PROJECT_VERSION}")
set_target_properties(cppstarter_cli PROPERTIES OUTPUT_NAME cppstarter)
add_warnings(cppstarter_cli)

install(TARGETS cppstarter cppstarter_cli
  EXPORT cppstarterTargets
  ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
  RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})

install(DIRECTORY include/ DESTINATION ${CMAKE_INSTALL_INCLUDEDIR})

install(EXPORT cppstarterTargets
  FILE cppstarterTargets.cmake
  NAMESPACE cppstarter::
  DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/cppstarter)

configure_package_config_file(
  cmake/cppstarterConfig.cmake.in
  ${CMAKE_CURRENT_BINARY_DIR}/cppstarterConfig.cmake
  INSTALL_DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/cppstarter)

write_basic_package_version_file(
  ${CMAKE_CURRENT_BINARY_DIR}/cppstarterConfigVersion.cmake
  VERSION ${PROJECT_VERSION}
  COMPATIBILITY SameMajorVersion)

install(FILES
  ${CMAKE_CURRENT_BINARY_DIR}/cppstarterConfig.cmake
  ${CMAKE_CURRENT_BINARY_DIR}/cppstarterConfigVersion.cmake
  DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/cppstarter)

include(CTest)
if(BUILD_TESTING)
  add_subdirectory(tests)
endif()
