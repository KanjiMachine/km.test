# The console runner uses a plugin system for loading unit tests.
# For this system to work, it is necessary to link 'km.test' dynamically, and unit tests MUST do the same.
get_target_property(_KM_TEST_LIBRARY_TYPE km::test TYPE)
if(NOT "${_KM_TEST_LIBRARY_TYPE}" STREQUAL "SHARED_LIBRARY")
	message(
		FATAL_ERROR
		"'km.test' console runner requires 'km.test' to be built as shared library, which is not the case in the current configuration. Please either enable building as shared library (BUILD_SHARED_LIBS) or disable the console runner target (OPTION_KM_TEST_CONSOLE_RUNNER)."
	)
endif()

find_package(km.common REQUIRED)

add_executable(km_test_console_runner)

set_target_properties(
	km_test_console_runner PROPERTIES
	PROJECT_LABEL "km.test console runner"
	FOLDER "km/tools"
	OUTPUT_NAME "km.test.console_runner"
)

# Make project headers accessible by specifying their path from the source directory.
set(PRIVATE_PREFIX "private")
set(SCRIPTS_PREFIX "cmake")
target_include_directories(
	km_test_console_runner
	PRIVATE
		"${PRIVATE_PREFIX}"
)

get_target_property(_DEFAULT_UNIT_TESTS_DIRECTORY_NAME km::test KM_TEST_DEFAULT_UNIT_TESTS_DIRECTORY_NAME)
target_compile_definitions(
	km_test_console_runner
	PRIVATE
		"KM_TEST_CONSOLE_RUNNER_DEFAULT_UNIT_TESTS_DIR=\"${_DEFAULT_UNIT_TESTS_DIRECTORY_NAME}\""
)
unset(_DEFAULT_UNIT_TESTS_DIRECTORY_NAME)

target_link_libraries(
	km_test_console_runner
	PRIVATE
		km::common
		km::test
)

# Private sources.
set(
	PRIVATE_SOURCES
	"main.cc"
)
list(TRANSFORM PRIVATE_SOURCES PREPEND "${PRIVATE_PREFIX}/")

# CMake scripts.
set(
	SCRIPTS_SOURCES
	"functions.cmake"
)
list(TRANSFORM SCRIPTS_SOURCES PREPEND "${SCRIPTS_PREFIX}/")

target_sources(
	km_test_console_runner
	PRIVATE
		${PRIVATE_SOURCES}
		${SCRIPTS_SOURCES}
)

# Create IDE filters for source files, based on their path.
source_group(
	TREE "${CMAKE_CURRENT_SOURCE_DIR}/${PRIVATE_PREFIX}"
	PREFIX "Private sources"
	FILES ${PRIVATE_SOURCES}
)
source_group(
	TREE "${CMAKE_CURRENT_SOURCE_DIR}/${SCRIPTS_PREFIX}"
	PREFIX "CMake scripts"
	FILES ${SCRIPTS_SOURCES}
)

add_dependencies(
	km_test_console_runner
	km_cmake
)

km_install_target(
	km_test_console_runner
	EXPORT_NAME km::tools::test_console_runner
	COMPONENT console_runner
)

km_install_cmake_script(
	"cmake/functions.cmake"
	COMPONENT console_runner
)
