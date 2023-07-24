# FILE_SET requires at least version 3.23.
cmake_minimum_required(VERSION 3.23)

# Enable grouping projects into folders. It also groups CMake targets together.
set_property(GLOBAL PROPERTY USE_FOLDERS ON)

# Add km.cmake to the module path.
set(KM_CMAKE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/../km.cmake" CACHE PATH "Path to the km.cmake modules.")
list(APPEND CMAKE_MODULE_PATH "${KM_CMAKE_PATH}")

project(
	km.test
	VERSION 0.1
	DESCRIPTION "C++ unit test framework."
	LANGUAGES CXX
)

include(km-cmake OPTIONAL)
if(NOT COMMAND km_cmake_check_version)
	message(FATAL_ERROR "Failed to include the km-cmake module. Make sure that it has been installed correctly or that KM_CMAKE_PATH points to the directory containing the km.cmake modules.")
endif()
km_cmake_check_version(1)

# User-configurable settings.

# OPTION_KM_TEST_CONSOLE_RUNNER
set(OPTION_KM_TEST_CONSOLE_RUNNER OFF CACHE BOOL "Enable building the km.test console runner.")

# General C++ settings.
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED TRUE)

add_subdirectory("source")

if(OPTION_KM_TEST_CONSOLE_RUNNER)
	message(STATUS "Building the test console runner.")
	add_subdirectory("console_runner")
endif()

km_generate_package_config()
