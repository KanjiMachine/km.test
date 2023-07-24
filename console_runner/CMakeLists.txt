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
target_include_directories(
	km_test_console_runner
	PRIVATE
		"${PRIVATE_PREFIX}"
)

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

target_sources(
	km_test_console_runner
	PRIVATE
		${PRIVATE_SOURCES}
)

# Create IDE filters for source files, based on their path.
source_group(
	TREE "${CMAKE_CURRENT_SOURCE_DIR}/${PRIVATE_PREFIX}"
	PREFIX "Private sources"
	FILES ${PRIVATE_SOURCES}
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
