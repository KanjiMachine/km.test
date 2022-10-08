# CMake command install(RUNTIME_DEPENDENCY_SET) requires at least version 3.21.
cmake_minimum_required(VERSION 3.21)

# Enable grouping projects into folders. It also groups CMake targets together.
set_property(GLOBAL PROPERTY USE_FOLDERS ON)

project(
	KM.Test
	VERSION 0.1
	DESCRIPTION "Unit test framework."
	LANGUAGES CXX
)

# Sensible defaults for the CMAKE_INSTALL_* variables used in the install() command.
include(GNUInstallDirs)

# Some useful functions.
include("CMake/Common.cmake")

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED TRUE)

# Place all the target outputs in a common directory.
# This makes things easier when debugging the projects from the IDE because all
# the built dependencies are in a common place (no need to set PATH for them).
set(KM_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/Output/$<CONFIG>")
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY "${KM_OUTPUT_DIRECTORY}")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${KM_OUTPUT_DIRECTORY}")
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${KM_OUTPUT_DIRECTORY}")
set(CMAKE_PDB_OUTPUT_DIRECTORY "${KM_OUTPUT_DIRECTORY}")
# Put all the projects under a common IDE filter.
set(CMAKE_FOLDER "KM/Test")
# All the exported targets will be prefixed with this namespace.
set(KM_EXPORT_NAMESPACE "KM::")
# The CMake files will be installed under this prefix.
set(KM_CMAKE_INSTALL_PREFIX "lib/cmake/${PROJECT_NAME}")

# Add a custom target that collects all the CMake scripts.
add_custom_target(km_test_cmake_scripts)
set_target_properties(
	km_test_cmake_scripts PROPERTIES
	PROJECT_LABEL "CMake scripts"
)
km_target_sources(
	km_test_cmake_scripts
	"CMake/Common.cmake"
	"CMake/${PROJECT_NAME}-config.cmake.in"
)

# Add the Source subdirectory.
add_subdirectory("Source")

# Add the ConsoleRunner subdirectory.
add_subdirectory("ConsoleRunner")
